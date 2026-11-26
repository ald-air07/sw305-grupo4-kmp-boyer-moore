#include "strmatch/strmatch.hpp"

namespace strmatch {

std::vector<std::size_t> kmp_lps(std::string_view p) {
    const std::size_t m = p.size();
    std::vector<std::size_t> lps(m, 0);
    // Invariante: len = lps[q-1], es decir, p[0..len) es el borde más largo de p[0..q).
    std::size_t len = 0;
    for (std::size_t q = 1; q < m; ++q) {
        while (len > 0 && p[q] != p[len]) len = lps[len - 1];
        if (p[q] == p[len]) ++len;
        lps[q] = len;
    }
    return lps;
}

namespace {
template <bool Count>
Positions kmp_impl(std::string_view t, std::string_view p, Stats* stats) {
    Positions out;
    const std::size_t n = t.size(), m = p.size();
    if (m == 0 || m > n) return out;
    const std::vector<std::size_t> lps = kmp_lps(p);
    std::uint64_t cmp = 0;
    // Invariante: p[0..j) == t[i-j..i). Cada iteración avanza i o reduce j,
    // por lo que el total de comparaciones es <= 2n.
    std::size_t j = 0;
    for (std::size_t i = 0; i < n; ++i) {
        for (;;) {
            if constexpr (Count) ++cmp;
            if (t[i] == p[j]) { ++j; break; }
            if (j == 0) break;
            j = lps[j - 1];  // conserva el borde ya reconocido
        }
        if (j == m) {
            out.push_back(i + 1 - m);
            j = lps[m - 1];
        }
    }
    if constexpr (Count) stats->comparisons += cmp;
    return out;
}
}  // namespace

Positions kmp_search(std::string_view text, std::string_view pattern, Stats* stats) {
    return stats ? kmp_impl<true>(text, pattern, stats)
                 : kmp_impl<false>(text, pattern, nullptr);
}

}  // namespace strmatch
