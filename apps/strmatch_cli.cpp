// Herramienta de procesamiento de texto: busca un patrón en un archivo.
//   Uso: ./strmatch_cli <kmp|bm|bm_galil|ingenuo> <patrón> <archivo>
#include "strmatch/strmatch.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <kmp|bm|bm_galil|ingenuo> <patrón> <archivo>\n";
        return 2;
    }
    const std::string algo = argv[1], pattern = argv[2];
    std::ifstream in(argv[3], std::ios::binary);
    if (!in) { std::cerr << "No se pudo abrir " << argv[3] << "\n"; return 1; }
    std::ostringstream buf;
    buf << in.rdbuf();
    const std::string text = buf.str();

    strmatch::Stats st;
    strmatch::Positions pos;
    if (algo == "kmp") pos = strmatch::kmp_search(text, pattern, &st);
    else if (algo == "bm") pos = strmatch::boyer_moore_search(text, pattern, &st, false);
    else if (algo == "bm_galil") pos = strmatch::boyer_moore_search(text, pattern, &st, true);
    else if (algo == "ingenuo") pos = strmatch::naive_search(text, pattern, &st);
    else { std::cerr << "Algoritmo desconocido: " << algo << "\n"; return 2; }

    for (std::size_t p : pos) std::cout << p << '\n';
    std::cerr << pos.size() << " coincidencia(s), " << st.comparisons
              << " comparaciones, n = " << text.size() << ", m = " << pattern.size() << '\n';
    return 0;
}
