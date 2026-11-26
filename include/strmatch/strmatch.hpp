// strmatch.hpp — Emparejamiento exacto de cadenas: Ingenuo, KMP y Boyer-Moore.
// UNI · FIIS · SW305 · Grupo 4 · Tema 4.a
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace strmatch {

// Contador opcional de comparaciones de caracteres (para el análisis empírico).
struct Stats {
    std::uint64_t comparisons = 0;
};

using Positions = std::vector<std::size_t>;

// ---------------------------------------------------------------------------
// Algoritmo ingenuo (línea base).
//   Pre : |pattern| = m >= 1, |text| = n >= 0.
//   Post: devuelve, en orden creciente, todo i con text[i..i+m) == pattern.
//   Costo: O((n - m + 1) · m) peor caso.
// ---------------------------------------------------------------------------
Positions naive_search(std::string_view text, std::string_view pattern,
                       Stats* stats = nullptr);

// ---------------------------------------------------------------------------
// Knuth-Morris-Pratt.
//   lps[q] = longitud del prefijo propio más largo de pattern[0..q] que
//            también es sufijo de pattern[0..q].   Costo: Θ(m).
//   Búsqueda: Θ(n) tras el preprocesamiento → Θ(n + m) total.
// ---------------------------------------------------------------------------
std::vector<std::size_t> kmp_lps(std::string_view pattern);

Positions kmp_search(std::string_view text, std::string_view pattern,
                     Stats* stats = nullptr);

// ---------------------------------------------------------------------------
// Boyer-Moore (regla del mal carácter + regla fuerte del buen sufijo).
//   Compara de derecha a izquierda; desplaza max(malCarácter, buenSufijo).
//   Preprocesamiento: Θ(m + |Σ|).  Búsqueda: O(n/m) mejor caso,
//   O(n·m) peor caso sin Galil, O(n + m) con la regla de Galil.
// ---------------------------------------------------------------------------
//   Nota: guarda una vista (string_view) del patrón; el patrón debe vivir
//   al menos tanto como el objeto BoyerMoore.
class BoyerMoore {
public:
    static constexpr std::size_t kAlphabet = 256;

    explicit BoyerMoore(std::string_view pattern, bool use_galil = false);

    Positions search(std::string_view text, Stats* stats = nullptr) const;

    std::string_view pattern() const noexcept { return pattern_; }
    // last[c]: última posición de c en el patrón, o -1 si no aparece.
    const std::array<std::ptrdiff_t, kAlphabet>& bad_char_table() const noexcept { return last_; }
    // good_suffix[i]: desplazamiento cuando el fallo ocurre en la posición i.
    const std::vector<std::size_t>& good_suffix_table() const noexcept { return good_suffix_; }

private:
    template <bool Count>
    Positions search_impl(std::string_view text, Stats* stats) const;

    std::string_view pattern_;
    bool use_galil_;
    std::array<std::ptrdiff_t, kAlphabet> last_{};
    std::vector<std::size_t> good_suffix_;
};

Positions boyer_moore_search(std::string_view text, std::string_view pattern,
                             Stats* stats = nullptr, bool use_galil = false);

}  // namespace strmatch
