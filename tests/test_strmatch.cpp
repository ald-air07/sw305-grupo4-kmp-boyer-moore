// Pruebas de corrección: casos de las diapositivas + validación aleatoria
// cruzada contra el algoritmo ingenuo.
//   Uso: ./test_strmatch [casos_aleatorios] [semilla]
#include "strmatch/strmatch.hpp"

#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace strmatch;

static int failures = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            ++failures;                                                          \
            std::cerr << __FILE__ << ":" << __LINE__ << "  FALLO: " #cond "\n"; \
        }                                                                        \
    } while (0)

static bool all_agree(const std::string& t, const std::string& p, const Positions& expected) {
    Stats s;
    return naive_search(t, p) == expected && kmp_search(t, p) == expected &&
           kmp_search(t, p, &s) == expected && boyer_moore_search(t, p) == expected &&
           boyer_moore_search(t, p, &s, true) == expected;
}

static void fixed_cases() {
    // Diapositiva 1 / 5: ABABABACA, patrón ABABACA → posición 2.
    CHECK(all_agree("ABABABACA", "ABABACA", {2}));
    // Diapositiva 3: tabla LPS de ABABACA.
    CHECK((kmp_lps("ABABACA") == std::vector<std::size_t>{0, 0, 1, 2, 3, 0, 1}));
    // Diapositiva 7: mal carácter, X no está en CASA.
    CHECK(all_agree("XXXXCASA", "CASA", {4}));
    CHECK(BoyerMoore("CASA").bad_char_table()['X'] == -1);
    // Diapositiva 8: buen sufijo en ABAB.
    CHECK(all_agree("CBABAB", "ABAB", {2}));
    // Diapositiva 9: motivo de ADN.
    CHECK(all_agree("ACGTACGTAC", "ACGT", {0, 4}));
    CHECK(all_agree("ACGTACGTAC", "ACGA", {}));
    // Bordes y casos degenerados.
    CHECK(all_agree("AAAAA", "AA", {0, 1, 2, 3}));
    CHECK(all_agree("ABC", "ABCD", {}));
    CHECK(all_agree("", "A", {}));
    CHECK(all_agree("A", "A", {0}));
    CHECK(naive_search("ABC", "").empty() && kmp_search("ABC", "").empty() &&
          boyer_moore_search("ABC", "").empty());

    // Peor caso de BM sin Galil vs con Galil: T = A^n, P = A^m.
    const std::string t(2000, 'A'), p(50, 'A');
    Stats plain, galil, kmp;
    boyer_moore_search(t, p, &plain, false);
    boyer_moore_search(t, p, &galil, true);
    kmp_search(t, p, &kmp);
    CHECK(plain.comparisons == (t.size() - p.size() + 1) * p.size());  // Θ(nm)
    CHECK(galil.comparisons <= 2 * t.size());                          // O(n)
    CHECK(kmp.comparisons <= 2 * t.size());                            // O(n)
}

static void random_cases(long cases, unsigned seed) {
    std::mt19937 rng(seed);
    const std::string alphabets[] = {"AB", "ACGT", "abcdefghijklmnopqrstuvwxyz"};
    for (long c = 0; c < cases; ++c) {
        const std::string& sigma = alphabets[c % 3];
        std::uniform_int_distribution<std::size_t> pick(0, sigma.size() - 1);
        const std::size_t n = std::uniform_int_distribution<std::size_t>(0, 200)(rng);
        const std::size_t m = std::uniform_int_distribution<std::size_t>(1, 12)(rng);
        std::string t(n, ' '), p(m, ' ');
        for (auto& ch : t) ch = sigma[pick(rng)];
        for (auto& ch : p) ch = sigma[pick(rng)];
        // A veces se inserta el patrón para forzar coincidencias.
        if (n >= m && c % 2 == 0) {
            const std::size_t pos = std::uniform_int_distribution<std::size_t>(0, n - m)(rng);
            t.replace(pos, m, p);
        }
        if (!all_agree(t, p, naive_search(t, p))) {
            ++failures;
            std::cerr << "FALLO aleatorio: t=\"" << t << "\" p=\"" << p << "\"\n";
            if (failures > 10) return;
        }
    }
}

int main(int argc, char** argv) {
    const long cases = argc > 1 ? std::atol(argv[1]) : 132921;
    const unsigned seed = argc > 2 ? static_cast<unsigned>(std::atol(argv[2])) : 2026u;
    fixed_cases();
    random_cases(cases, seed);
    if (failures) {
        std::cerr << failures << " fallo(s)\n";
        return 1;
    }
    std::cout << "OK: casos fijos + " << cases << " casos aleatorios (semilla " << seed << ")\n";
    return 0;
}
