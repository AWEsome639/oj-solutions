#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef long long i64;
static const u64 MOD = 1000000007ULL;
static const int PRE = 40005;
static u64 fibpre[PRE];
static inline u64 mul(u64 a, u64 b) { return a * b % MOD; }
// symmetric 2x2 matrix [[a,b],[b,c]]
struct Sym { u64 a, b, c; };
// P' = P * P
static inline Sym squareSym(const Sym &p) {
    u64 bb = mul(p.b, p.b);
    Sym r;
    r.a = (mul(p.a, p.a) + bb) % MOD;
    r.b = mul(p.b, (p.a + p.c) % MOD);
    r.c = (bb + mul(p.c, p.c)) % MOD;
    return r;
}
// symmetric P * symmetric A (commuting powers of same matrix)
static inline Sym mulSym(const Sym &p, const Sym &q) {
    Sym r;
    r.a = (mul(p.a, q.a) + mul(p.b, q.b)) % MOD;
    r.b = (mul(p.a, q.b) + mul(p.b, q.c)) % MOD;
    r.c = (mul(p.b, q.b) + mul(p.c, q.c)) % MOD;
    return r;
}
static const int BUFSIZE = 1 << 20;
static char inbuf[BUFSIZE], outbuf[BUFSIZE];
static int inPos = 0, inLen = 0, outPos = 0;
static inline int gc() {
    if (inPos >= inLen) {
        inLen = (int)fread(inbuf, 1, BUFSIZE, stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return inbuf[inPos++];
}
static inline u64 readU64() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    u64 x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline void flushOut() { if (outPos) { fwrite(outbuf, 1, outPos, stdout); outPos = 0; } }
static inline void writeU64(u64 x) {
    char tmp[24]; int l = 0;
    if (x == 0) tmp[l++] = '0';
    else { while (x) { tmp[l++] = char('0' + x % 10); x /= 10; } }
    while (l) outbuf[outPos++] = tmp[--l];
    outbuf[outPos++] = '\n';
    if (outPos > BUFSIZE - 30) flushOut();
}
int main() {
    fibpre[0] = 0; fibpre[1] = 1;
    for (int i = 2; i < PRE; ++i) fibpre[i] = (fibpre[i - 1] + fibpre[i - 2]) % MOD;
    int T = (int)readU64();
    while (T--) {
        u64 c = readU64(), k = readU64(), N = readU64();
        // A = Q^k = [[F_{k-1}, F_k],[F_k, F_{k+1}]]
        Sym A;
        A.a = fibpre[k - 1];
        A.b = fibpre[k];
        A.c = fibpre[k + 1];
        // u = [F_c, F_{c+1}], W = A*u
        u64 ux = fibpre[c], uy = fibpre[c + 1];
        u64 wx = (mul(A.a, ux) + mul(A.b, uy)) % MOD;
        u64 wy = (mul(A.b, ux) + mul(A.c, uy)) % MOD;
        Sym P{1, 0, 1};
        u64 vx = 0, vy = 0;
        int top = 63 - __builtin_clzll(N);
        for (int bit = top; bit >= 0; --bit) {
            // double: V <- V + P*V, P <- P*P
            Sym oldP = P;
            u64 pv_x = (mul(oldP.a, vx) + mul(oldP.b, vy)) % MOD;
            u64 pv_y = (mul(oldP.b, vx) + mul(oldP.c, vy)) % MOD;
            vx = (vx + pv_x) % MOD;
            vy = (vy + pv_y) % MOD;
            P = squareSym(oldP);
            if ((N >> bit) & 1ULL) {
                // add P * W (P = A^{2L})
                u64 pw_x = (mul(P.a, wx) + mul(P.b, wy)) % MOD;
                u64 pw_y = (mul(P.b, wx) + mul(P.c, wy)) % MOD;
                vx = (vx + pw_x) % MOD;
                vy = (vy + pw_y) % MOD;
                P = mulSym(P, A);
            }
        }
        writeU64(vx);
    }
    flushOut();
    return 0;
}
