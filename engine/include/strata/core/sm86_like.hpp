#pragma once
// The alesha-pro fork's RTX 3090 paths (merged from alesha-pro/Strata) are gated on compute capability 8.6, the card
// they were measured on.  An 8.9 card (RTX 4090) takes them too by default; STRATA_SM89_AS_86=0 keeps them on 8.6 only,
// as the fork shipped them.
//
// Measured on an RTX 4090 (24 GB, 450 W, driver 621.35, Windows 11), Qwen4 35B-A3B UD-Q4_K_XL, 64K context, MTP draft
// --spec 4, STRATA_PREFILL_CPU_SHARE=0, median of 3, decode tok/s off -> on: rename edit 508.8 -> 808.4, refactor edit
// 381.1 -> 550.0, prose 241.8 -> 268.6, code 302.9 -> 314.8, plain code 184.6 -> 184.7, plain prose 183.3 -> 185.9;
// prompt reading (8192 tokens) 9385 -> 9809 tok/s.  The gain is the fork's Qwen4 draft defaults (cards_sm86 in
// generate.cpp; STRATA_SM86_PERF=0 turns those alone off).  tools/quant_quality.py, off vs on, 4- and 8-row windows:
// top-1 100.00 %, KL 0 over 4,995 positions (the logits are bit for bit the same).  The text can still differ from
// the switch off because STRATA_PREFILL_KV_LEND keeps more experts on the card, as a different cache size does.
#include <cstdlib>

namespace strata::core {

inline bool sm89_as_86() {
    static const bool on = [] {
        const char* v = std::getenv("STRATA_SM89_AS_86");
        return !(v != nullptr && v[0] == '0');
    }();
    return on;
}

/// compute capability major.minor is 8.6, or 8.9 unless STRATA_SM89_AS_86=0
inline bool sm86_like(int major, int minor) { return major == 8 && (minor == 6 || (minor == 9 && sm89_as_86())); }

/// the same for a compute capability written as 10 * major + minor (86, 89)
inline bool sm86_like_cc(int cc) { return cc == 86 || (cc == 89 && sm89_as_86()); }

}  // namespace strata::core
