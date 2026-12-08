// LOJ 179 Nim 积
// nim 乘法: Fermat 2 次幂分解 + 8 次表/16 位表加速
#include <cstdio>
#include <cstdint>
typedef uint32_t u32;
static uint16_t T8[65536];
static uint16_t TB[65536];
u32 mul_rec(u32 x, u32 y) {
    if (x < 2 || y < 2) return x * y;
    u32 F = 2;
    while ((uint64_t)F * F <= (uint64_t)(x > y ? x : y)) F = F * F;
    u32 a = x / F, b = x % F, c = y / F, d = y % F;
    u32 t1 = mul_rec(a, c);
    u32 t2 = mul_rec(a, d) ^ mul_rec(b, c);
    u32 t3 = mul_rec(b, d);
    return (t1 * F) ^ mul_rec(t1, F / 2) ^ (t2 * F) ^ t3;
}
static inline u32 mul16(u32 x, u32 y) {
    u32 a = x >> 8, b = x & 255, c = y >> 8, d = y & 255;
    u32 t1 = T8[(a << 8) | c];
    u32 t2 = T8[(a << 8) | d] ^ T8[(b << 8) | c];
    u32 t3 = T8[(b << 8) | d];
    return (t1 << 8) ^ T8[(t1 << 8) | 128] ^ (t2 << 8) ^ t3;
}
static inline u32 nim_mul(u32 x, u32 y) {
    u32 a = x >> 16, b = x & 65535, c = y >> 16, d = y & 65535;
    u32 t1 = mul16(a, c);
    u32 t2 = mul16(a, d) ^ mul16(b, c);
    u32 t3 = mul16(b, d);
    return (t1 << 16) ^ TB[t1] ^ (t2 << 16) ^ t3;
}
static u32 SA, SB, SC;
static inline u32 rng() {
    SA ^= SA << 16; SA ^= SA >> 5; SA ^= SA << 1;
    u32 t = SA; SA = SB; SB = SC; SC ^= t ^ SA;
    return SC;
}
int main() {
    for (u32 a = 0; a < 256; a++) for (u32 b = 0; b < 256; b++) {
        if (a < 2 || b < 2) { T8[(a << 8) | b] = a * b; continue; }
        const u32 F = 16;
        u32 aa = a / F, bb = a % F, cc = b / F, dd = b % F;
        u32 t1 = mul_rec(aa, cc);
        u32 t2 = mul_rec(aa, dd) ^ mul_rec(bb, cc);
        u32 t3 = mul_rec(bb, dd);
        T8[(a << 8) | b] = (uint16_t)((t1 * F) ^ mul_rec(t1, F / 2) ^ (t2 * F) ^ t3);
    }
    for (u32 t = 0; t < 65536; t++) TB[t] = (uint16_t)mul16(t, 32768);
    unsigned long long Tt;
    if (scanf("%llu %u %u %u", &Tt, &SA, &SB, &SC) != 4) return 0;
    u32 lastans = 0;
    for (unsigned long long i = 0; i < Tt; i++) {
        u32 x = rng() + lastans, y = rng();
        lastans = nim_mul(x, y);
    }
    printf("%u\n", lastans);
    return 0;
}
