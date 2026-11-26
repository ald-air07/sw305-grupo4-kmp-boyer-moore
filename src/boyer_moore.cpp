#include "strmatch/strmatch.hpp"

#include <algorithm>

namespace strmatch {

namespace {
// suff[i] = longitud del sufijo más largo de p[0..i] que es sufijo de p.
std::vector<std::ptrdiff_t> suffixes(std::string_view p) {
    const auto m = static_cast<std::ptrdiff_t>(p.size());
    std::vector<std::ptrdiff_t> suff(p.size(), 0);
    suff[m - 1] = m;
    std::ptrdiff_t g = m - 1, f = m - 1;
    for (std::ptrdiff_t i = m - 2; i >= 0; --i) {
        if (i > g && suff[i + m - 1 - f] < i - g) {
            suff[i] = suff[i + m - 1 - f];
        } else {
            if (i < g) g = i;
            f = i;
            while (g >= 0 && p[g] == p[g + m - 1 - f]) --g;
            suff[i] = f - g;
        }
    }
    return suff;
}
}  // namespace

BoyerMoore::BoyerMoore(std::string_view pattern, bool use_galil)
    : pattern_(pattern), use_galil_(use_galil) {
    const auto m = static_cast<std::ptrdiff_t>(pattern_.size());
    last_.fill(-1);
    if (m == 0) return;

    // Regla del mal carácter: última aparición de cada símbolo.
    for (std::ptrdiff_t i = 0; i < m; ++i)
        last_[static_cast<unsigned char>(pattern_[i])] = i;

    // Regla fuerte del buen sufijo (Charras & Lecroq).
    const auto suff = suffixes(pattern_);
    good_suffix_.assign(pattern_.size(), pattern_.size());
    std::ptrdiff_t j = 0;
    for (std::ptrdiff_t i = m - 1; i >= -1; --i) {
        if (i == -1 || suff[i] == i + 1) {
            for (; j < m - 1 - i; ++j)
                if (good_suffix_[j] == pattern_.size())
                    good_suffix_[j] = static_cast<std::size_t>(m - 1 - i);
        }
    }
    for (std::ptrdiff_t i = 0; i <= m - 2; ++i)
        good_suffix_[m - 1 - suff[i]] = static_cast<std::size_t>(m - 1 - i);
}

template <bool Count>
Positions BoyerMoore::search_impl(std::string_view t, Stats* stats) const {
    Positions out;
    const auto n = static_cast<std::ptrdiff_t>(t.size());
    const auto m = static_cast<std::ptrdiff_t>(pattern_.size());
    if (m == 0 || m > n) return out;

    std::uint64_t cmp = 0;
    std::ptrdiff_t s = 0;      // desplazamiento actual de la ventana
    std::ptrdiff_t floor = 0;  // Galil: p[0..floor) ya se sabe que coincide
    while (s <= n - m) {
        std::ptrdiff_t i = m - 1;
        while (i >= floor) {
            if constexpr (Count) ++cmp;
            if (pattern_[i] != t[s + i]) break;
            --i;
        }
        if (i < floor) {  // coincidencia completa
            out.push_back(static_cast<std::size_t>(s));
            const auto period = static_cast<std::ptrdiff_t>(good_suffix_[0]);
            if (use_galil_) floor = m - period;
            s += period;
        } else {
            const std::ptrdiff_t bc = i - last_[static_cast<unsigned char>(t[s + i])];
            const auto gs = static_cast<std::ptrdiff_t>(good_suffix_[i]);
            floor = 0;
            s += std::max(bc, gs);
        }
    }
    if constexpr (Count) stats->comparisons += cmp;
    return out;
}

Positions BoyerMoore::search(std::string_view text, Stats* stats) const {
    return stats ? search_impl<true>(text, stats) : search_impl<false>(text, nullptr);
}

Positions boyer_moore_search(std::string_view text, std::string_view pattern,
                             Stats* stats, bool use_galil) {
    return BoyerMoore(pattern, use_galil).search(text, stats);
}

}  // namespace strmatch
