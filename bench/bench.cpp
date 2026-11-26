// Benchmark: tiempo real y comparaciones vs longitud del patrón m.
// Por defecto: 3 algoritmos × 4 escenarios × 9 tamaños × 7 repeticiones = 756 mediciones.
//
//   Uso: ./bench [--n N] [--reps R] [--galil] [--seed S] [--out archivo.csv]
//
// Escenarios
//   aleatorio   : texto y patrón uniformes sobre Σ = {a..z}
//   repeticion  : T = A^n, P = A^m        (peor caso de BM sin Galil)
//   casi        : T = A^n, P = A^(m-1)B   (peor caso del ingenuo)
//   adn         : texto uniforme sobre {A,C,G,T}, patrón tomado del texto
#include "strmatch/strmatch.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace strmatch;
using Clock = std::chrono::steady_clock;

namespace {

std::string random_string(std::size_t len, const std::string& sigma, std::mt19937& rng) {
    std::uniform_int_distribution<std::size_t> pick(0, sigma.size() - 1);
    std::string s(len, ' ');
    for (auto& c : s) c = sigma[pick(rng)];
    return s;
}

struct Scenario {
    std::string name;
    std::function<std::pair<std::string, std::string>(std::size_t n, std::size_t m)> make;
};

struct Algorithm {
    std::string name;
    std::function<Positions(const std::string&, const std::string&, Stats*)> run;
};

}  // namespace

int main(int argc, char** argv) {
    std::size_t n = 1'000'000;
    int reps = 7;
    bool galil = false;
    unsigned seed = 2026;
    std::string out_path = "results/bench.csv";
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto next = [&]() -> std::string {
            if (i + 1 >= argc) { std::cerr << "falta valor para " << a << "\n"; std::exit(2); }
            return argv[++i];
        };
        if (a == "--n") n = std::stoul(next());
        else if (a == "--reps") reps = std::stoi(next());
        else if (a == "--galil") galil = true;
        else if (a == "--seed") seed = static_cast<unsigned>(std::stoul(next()));
        else if (a == "--out") out_path = next();
        else { std::cerr << "opción desconocida: " << a << "\n"; return 2; }
    }

    std::mt19937 rng(seed);
    const std::vector<std::size_t> sizes = {2, 4, 8, 16, 32, 64, 128, 256, 512};

    const std::vector<Scenario> scenarios = {
        {"aleatorio", [&](std::size_t n_, std::size_t m) {
             return std::make_pair(random_string(n_, "abcdefghijklmnopqrstuvwxyz", rng),
                                   random_string(m, "abcdefghijklmnopqrstuvwxyz", rng));
         }},
        {"repeticion", [](std::size_t n_, std::size_t m) {
             return std::make_pair(std::string(n_, 'A'), std::string(m, 'A'));
         }},
        {"casi", [](std::size_t n_, std::size_t m) {
             return std::make_pair(std::string(n_, 'A'), std::string(m - 1, 'A') + 'B');
         }},
        {"adn", [&](std::size_t n_, std::size_t m) {
             std::string t = random_string(n_, "ACGT", rng);
             std::uniform_int_distribution<std::size_t> pos(0, n_ - m);
             return std::make_pair(t, t.substr(pos(rng), m));
         }},
    };

    std::vector<Algorithm> algos = {
        {"ingenuo", [](const std::string& t, const std::string& p, Stats* s) { return naive_search(t, p, s); }},
        {"kmp", [](const std::string& t, const std::string& p, Stats* s) { return kmp_search(t, p, s); }},
        {"bm", [](const std::string& t, const std::string& p, Stats* s) { return boyer_moore_search(t, p, s, false); }},
    };
    if (galil)
        algos.push_back({"bm_galil", [](const std::string& t, const std::string& p, Stats* s) {
                             return boyer_moore_search(t, p, s, true);
                         }});

    std::ofstream out(out_path);
    if (!out) { std::cerr << "no se pudo abrir " << out_path << "\n"; return 1; }
    out << "escenario,algoritmo,n,m,rep,tiempo_ns,comparaciones,coincidencias\n";

    std::size_t measurements = 0;
    for (const auto& sc : scenarios) {
        for (std::size_t m : sizes) {
            const auto [text, pattern] = sc.make(n, m);
            for (const auto& algo : algos) {
                // Comparaciones: una corrida instrumentada (determinista).
                Stats st;
                const std::size_t matches = algo.run(text, pattern, &st).size();
                for (int r = 0; r < reps; ++r) {
                    const auto t0 = Clock::now();
                    const auto res = algo.run(text, pattern, nullptr);
                    const auto t1 = Clock::now();
                    if (res.size() != matches) { std::cerr << "resultado inconsistente\n"; return 1; }
                    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
                    out << sc.name << ',' << algo.name << ',' << n << ',' << m << ',' << r << ','
                        << ns << ',' << st.comparisons << ',' << matches << '\n';
                    ++measurements;
                }
            }
            std::cerr << "  " << sc.name << "  m=" << m << " listo\n";
        }
    }
    std::cout << measurements << " mediciones escritas en " << out_path << "\n";
    return 0;
}
