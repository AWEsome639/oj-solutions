#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

typedef uint32_t u32;
typedef unsigned long long u64;
static const u32 MOD = 1000000007u;
static const u32 INV2 = 500000004u;

static inline u32 mulmod(u32 a, u32 b) { return (u32)((u64)a * b % MOD); }

/* ---------------- fast input ---------------- */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int readUInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c < 0) return -1; c = gc(); }
    long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return (int)x;
}

static u32 A[10][50005];

/* RPN program: op 0..2 = <,>,?  ; op 3 = leaf (arg = digit) */
static unsigned char opc[50010];
static int opa[50010];
static int L = 0;            /* program length */
static u32 stk[50010];

int main() {
    int n = readUInt();
    int m = readUInt();
    if (n < 0 || m < 1) return 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) A[i][j] = (u32)readUInt();

    /* ---- read expression ---- */
    static char S[50010];
    int sl = 0, c;
    c = gc();
    while (c >= 0 && !(c >= '0' && c <= '9') && c != '(') c = gc();   /* skip whitespace/EOL */
    while (c >= 0 && (c == '(' || c == ')' || c == '<' || c == '>' || c == '?' || (c >= '0' && c <= '9'))) {
        S[sl++] = (char)c; c = gc();
    }
    S[sl] = 0;

    /* ---- shunting yard: all ops equal precedence, left assoc ---- */
    static char ostk[50010];
    int otop = 0;
    for (int i = 0; i < sl; i++) {
        char ch = S[i];
        if (ch >= '0' && ch <= '9') { opc[L] = 3; opa[L] = ch - '0'; L++; }
        else if (ch == '(') { ostk[otop++] = ch; }
        else if (ch == ')') { while (otop > 0 && ostk[otop - 1] != '(') { --otop; char o = ostk[otop]; opc[L] = (o == '<') ? 0 : (o == '>') ? 1 : 2; L++; } --otop; }
        else { while (otop > 0 && ostk[otop - 1] != '(') { --otop; char o = ostk[otop]; opc[L] = (o == '<') ? 0 : (o == '>') ? 1 : 2; L++; } ostk[otop++] = ch; }
    }
    while (otop > 0) { --otop; char o = ostk[otop]; if (o != '(') { opc[L] = (o == '<') ? 0 : (o == '>') ? 1 : 2; L++; } }

    int nmask = 1 << m;
    /* count '?' in S = total t */
    int t = 0;
    for (int i = 0; i < sl; i++) if (S[i] == '?') t++;
    u64 p2t = 1;
    for (int i = 0; i < t; i++) p2t = p2t * 2 % MOD;

    /* ---- precompute f[mask] : 2^t-scaled probability that result rank >= k ---- */
    static u32 f[1 << 10];
    for (int mask = 0; mask < nmask; mask++) {
        int sp = 0;
        for (int i = 0; i < L; i++) {
            unsigned char o = opc[i];
            if (o == 3) { stk[sp++] = (u32)((mask >> opa[i]) & 1); }
            else {
                u32 b = stk[--sp], a = stk[sp - 1];
                u32 r;
                if (o == 0)      r = mulmod(a, b);                     /* min = AND */
                else if (o == 1) { u32 d = a + b; if (d >= MOD) d -= MOD;
                                   u32 p = mulmod(a, b); r = (d >= p) ? (d - p) : (d + MOD - p); }  /* a+b-ab */
                else             { u32 d = a + b; if (d >= MOD) d -= MOD;
                                   r = (d & 1u) ? ((d + MOD) >> 1) : (d >> 1); }  /* d/2 mod p */
                stk[sp - 1] = r;
            }
        }
        f[mask] = sp > 0 ? stk[0] : 0;
    }

    /* ---- per position ---- */
    u64 total = 0;
    static u32 vals[10]; static int idxs[10];
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < m; i++) { vals[i] = A[i][j]; idxs[i] = i; }
        /* insertion sort by (val,index) -- m <= 10 */
        for (int i = 1; i < m; i++) {
            u32 v = vals[i]; int ix = idxs[i]; int p = i - 1;
            while (p >= 0 && (vals[p] > v || (vals[p] == v && idxs[p] > ix))) { vals[p + 1] = vals[p]; idxs[p + 1] = idxs[p]; p--; }
            vals[p + 1] = v; idxs[p + 1] = ix;
        }
        u64 acc = vals[0] % MOD;             /* k = 0 term, f = 1 */
        u32 mask = 0;
        for (int k = m - 1; k >= 1; k--) {
            mask |= (1u << idxs[k]);
            u64 diff = (u64)vals[k] - vals[k - 1];
            acc += (u64)f[mask] * diff % MOD;
        }
        total = (total + acc) % MOD;
    }
    printf("%llu\n", total % MOD * p2t % MOD);
    return 0;
}
