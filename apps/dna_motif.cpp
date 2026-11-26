// Aplicación bioinformática: búsqueda de un motivo en un archivo FASTA,
// en la hebra directa y en la complementaria inversa.
//   Uso: ./dna_motif <motivo> <archivo.fasta> [kmp|bm]
#include "strmatch/strmatch.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

namespace {

std::string reverse_complement(const std::string& s) {
    std::string rc(s.rbegin(), s.rend());
    for (char& c : rc) {
        switch (c) {
            case 'A': c = 'T'; break;
            case 'T': c = 'A'; break;
            case 'C': c = 'G'; break;
            case 'G': c = 'C'; break;
            default: c = 'N';
        }
    }
    return rc;
}

std::string upper(std::string s) {
    for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 3 || argc > 4) {
        std::cerr << "Uso: " << argv[0] << " <motivo> <archivo.fasta> [kmp|bm]\n";
        return 2;
    }
    const std::string motif = upper(argv[1]);
    const std::string algo = argc == 4 ? argv[3] : "kmp";
    std::ifstream in(argv[2]);
    if (!in) { std::cerr << "No se pudo abrir " << argv[2] << "\n"; return 1; }

    auto search = [&](const std::string& t, const std::string& p) {
        return algo == "bm" ? strmatch::boyer_moore_search(t, p) : strmatch::kmp_search(t, p);
    };
    const std::string rc = reverse_complement(motif);

    std::string header, seq, line;
    auto flush = [&]() {
        if (header.empty() && seq.empty()) return;
        seq = upper(seq);
        const auto fwd = search(seq, motif);
        std::cout << ">" << header << "  (longitud " << seq.size() << ")\n";
        std::cout << "  hebra +: " << fwd.size() << " coincidencia(s)";
        for (std::size_t i = 0; i < std::min<std::size_t>(fwd.size(), 20); ++i) std::cout << ' ' << fwd[i];
        std::cout << '\n';
        if (rc != motif) {
            const auto rev = search(seq, rc);
            std::cout << "  hebra -: " << rev.size() << " coincidencia(s)";
            for (std::size_t i = 0; i < std::min<std::size_t>(rev.size(), 20); ++i) std::cout << ' ' << rev[i];
            std::cout << '\n';
        }
    };
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty() && line[0] == '>') {
            flush();
            header = line.substr(1);
            seq.clear();
        } else {
            seq += line;
        }
    }
    flush();
    return 0;
}
