#include "strmatch/strmatch.hpp"

namespace strmatch {

namespace {
template <bool Count>
Positions naive_impl(std::string_view t, std::string_view p, Stats* stats) {
    Positions out;
    const std::size_t n = t.size(), m = p.size();
    if (m == 0 || m > n) return out;
    std::uint64_t cmp = 0;
    for (std::size_t i = 0; i + m <= n; ++i) {
        std::size_t j = 0;
        while (j < m) {
            if constexpr (Count) ++cmp;
            if (t[i + j] != p[j]) break;
            ++j;
        }
        if (j == m) out.push_back(i);
    }
    if constexpr (Count) stats->comparisons += cmp;
    return out;
}
}  // namespace

Positions naive_search(std::string_view text, std::string_view pattern, Stats* stats) {
    return stats ? naive_impl<true>(text, pattern, stats)
                 : naive_impl<false>(text, pattern, nullptr);
}

}  // namespace strmatch
