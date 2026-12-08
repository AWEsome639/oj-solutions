// UOJ #124 【NOI2013】矩阵游戏  —— 标准 IO（附件只有 ex_matrix*.in/out，无 .h/grader.cpp，故必须有 main）
//
// 做法（仿射变换 + 费马小定理，O(len(n)+len(m))）
//   记一行的行首为 x = F[i][1]，则整行右移 m-1 次：
//       F[i][m] = am * x + badd,   am = a^(m-1),  badd = b*(1 + a + ... + a^(m-2))
//     a != 1: badd = b*(am-1)/(a-1)；a == 1: am = 1, badd = b*(m-1)（要用 (m-1) mod p！）
//   换行：x' = F[i+1][1] = c * F[i][m] + d = A*x + B, A = c*am, B = c*badd + d
//   连做 n-1 次（x1 = 1）：x_n = A^(n-1) + B*(A^(n-1)-1)/(A-1)（A == 1 时 = 1 + B*(n-1)，
//   此处要用 (n-1) mod p，因为是对 p 取模后的常数倍）
//   答案 = am * x_n + badd
//   指数一律 mod (p-1)（p 素数且 a,c ∈ [1,1e9] 都非 p 的倍数 ⇒ 底数可逆）；
//   常数倍一律 mod p。n、m 是十进制大数，边读边取模即可。

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdint>

static const long long P  = 1000000007LL;
static const long long P1 = 1000000006LL;   // p-1

static long long modpow(long long b, long long e, long long m) {
    b %= m; if (b < 0) b += m;
    long long r = 1 % m;
    while (e > 0) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}
static long long inv(long long x) { return modpow(x, P - 2, P); }

// ---- 极速读入：整个 stdin 一次性读进缓冲 ----
static char *BUF = nullptr;
static size_t BLEN = 0, BPOS = 0;

static void read_all() {
    size_t cap = 1 << 16, len = 0;
    char *b = (char *)malloc(cap);
    if (!b) { fprintf(stderr, "OOM\n"); exit(1); }
    for (;;) {
        if (len == cap) { cap <<= 1; b = (char *)realloc(b, cap); if (!b) exit(1); }
        size_t got = fread(b + len, 1, cap - len, stdin);
        len += got;
        if (got == 0) break;
    }
    BUF = b; BLEN = len; BPOS = 0;
}

// 取下一个十进制整数记号（跳过空白与前导零），返回去零后的 [s,s+n)
static void next_tok(const char **ps, size_t *pn) {
    while (BPOS < BLEN && (unsigned char)BUF[BPOS] <= ' ') BPOS++;
    size_t st = BPOS;
    while (BPOS < BLEN && BUF[BPOS] > ' ') BPOS++;
    // 去前导零
    while (st < BPOS && BUF[st] == '0') st++;
    *ps = BUF + st;
    *pn = BPOS - st;
}

static long long mod_of(const char *s, size_t n, long long m) {
    long long r = 0;
    for (size_t i = 0; i < n; ++i) r = (r * 10 + (long long)(s[i] - '0')) % m;
    return r;
}
static bool is_one_val(const char *s, size_t n) { return n == 1 && s[0] == '1'; }
static bool is_zero_val(const char *s, size_t n) { return n == 0; }  // 去零后为空 ⇒ 值为 0

int main() {
    read_all();

    const char *sn, *sm, *sa, *sb, *sc, *sd;
    size_t ln, lm, la, lb, lc, ld;
    next_tok(&sn, &ln);
    next_tok(&sm, &lm);
    next_tok(&sa, &la);
    next_tok(&sb, &lb);
    next_tok(&sc, &lc);
    next_tok(&sd, &ld);

    // n, m：huge。取 mod p 与 mod (p-1)，并记下是否恰为 1
    const long long n_modP  = mod_of(sn, ln, P);
    const long long n_modP1 = mod_of(sn, ln, P1);
    const long long m_modP  = mod_of(sm, lm, P);
    const long long m_modP1 = mod_of(sm, lm, P1);
    const bool n_is1 = is_one_val(sn, ln);
    const bool m_is1 = is_one_val(sm, lm);
    (void)is_zero_val; (void)n_is1; (void)m_is1;

    const long long n1_modP  = ((n_modP  - 1) % P  + P)  % P;   // (n-1) mod p
    const long long n1_modP1 = ((n_modP1 - 1) % P1 + P1) % P1;  // (n-1) mod (p-1)
    const long long m1_modP  = ((m_modP  - 1) % P  + P)  % P;   // (m-1) mod p
    const long long m1_modP1 = ((m_modP1 - 1) % P1 + P1) % P1;  // (m-1) mod (p-1)

    long long a = mod_of(sa, la, P);
    long long b = mod_of(sb, lb, P);
    long long c = mod_of(sc, lc, P);
    long long d = mod_of(sd, ld, P);

    // ---- 行内：x -> am*x + badd ----
    long long am, badd;
    if (a == 1) {                       // 等差退化：am = 1, badd = b*(m-1) mod p
        am = 1;
        badd = b * m1_modP % P;
    } else {                            // 等比：am = a^(m-1) mod p（指数 mod p-1）
        am = modpow(a, m1_modP1, P);
        badd = b * ((am - 1 + P) % P) % P * inv((a - 1 + P) % P) % P;
    }

    // ---- 换行：x' = A*x + B ----
    const long long A = c * am % P;
    const long long B = (c * badd % P + d) % P;

    long long xn;
    if (A == 1) {                       // 退化：x_n = 1 + B*(n-1) mod p
        xn = (1 + B * n1_modP) % P;
    } else {
        const long long An = modpow(A, n1_modP1, P);
        xn = (An + B * ((An - 1 + P) % P) % P * inv((A - 1 + P) % P)) % P;
    }

    const long long ans = (am * xn % P + badd) % P;
    printf("%lld\n", ans);
    return 0;
}
