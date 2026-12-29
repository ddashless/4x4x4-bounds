#pragma once
#define SIMDE_ENABLE_NATIVE_ALIASES
#include <simde/arm/neon.h>
// simde 0.7.2 has no vld2q_u64: words 0,2 in val[0], words 1,3 in val[1]
struct zr_u64x2x2 { uint64x2_t val[2]; };
static inline zr_u64x2x2 zr_vld2q_u64(const uint64_t* p) {
  const uint64_t e[2] = {p[0], p[2]}, o[2] = {p[1], p[3]};
  return {{vld1q_u64(e), vld1q_u64(o)}};
}
#define vld2q_u64 zr_vld2q_u64
