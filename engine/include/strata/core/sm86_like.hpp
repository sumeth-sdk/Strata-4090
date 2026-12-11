#pragma once
// The alesha-pro fork's RTX 3090 paths (merged from alesha-pro/Strata) are gated on compute capability 8.6: that is the card they
// were measured on.  STRATA_SM89_AS_86=1 (opt-in, for measuring them on an Ada card such as the RTX 4090) lets a compute capability
// 8.9 card take them too; unset or 0: 8.6 only, as the fork shipped them.  A path that measures faster on 8.9 gets its own default;
// this switch only opens the gates for the A/B.
#include <cstdlib>

namespace strata::core {

inline bool sm89_as_86() {
    static const bool on = [] {
        const char* v = std::getenv("STRATA_SM89_AS_86");
        return v != nullptr && v[0] == '1';
    }();
    return on;
}

/// compute capability major.minor is 8.6, or 8.9 with STRATA_SM89_AS_86=1
inline bool sm86_like(int major, int minor) { return major == 8 && (minor == 6 || (minor == 9 && sm89_as_86())); }

/// the same for a compute capability written as 10 * major + minor (86, 89)
inline bool sm86_like_cc(int cc) { return cc == 86 || (cc == 89 && sm89_as_86()); }

}  // namespace strata::core
