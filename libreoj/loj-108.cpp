// LibreOJ #108 多项式乘法
// ---------------------------------------------------------------------------
// 题目原文见 work/easy/loj108_statement.md（2026-12-04 从 api.loj.ac 抓取）。
//   输入 n, m (0 <= n, m <= 1e5)，两个多项式的系数各 n+1 / m+1 个，
//   保证 0 <= 系数 <= 9；输出乘积的 n+m+1 个系数。
//   限时 1000 ms，内存 256 MiB，比较器 integers，20 个测试点。
//
// 逐子任务覆盖表
// ---------------------------------------------------------------------------
// 本题评测只有一个 Sum 子任务，含 20 个测试点，无部分分档；因此按“数据形态”
// 列覆盖表，最后一列是本地实测手段：
//
//   子任务/数据形态        | 约束                          | 做法
//   -----------------------+-------------------------------+-------------------------
//   官方 20 个测试点       | 0<=n,m<=1e5, 0<=a_i,b_i<=9    | 单模 NTT（p=998244353）
//   n = m = 0              | 常数多项式                    | NTT 长度 1，直接乘
//   全零系数               | 结果全 0                      | 同上，无需特判
//   最大规模 n=m=1e5       | 长度 200001，NTT 长度 262144  | 同上，O(N log N)
//   最大系数 9 全取满      | c_k <= 81*(min(n,m)+1)        | 见下方“为什么单模就够”
//
// 算法一句话
// ---------------------------------------------------------------------------
// 把多项式乘法看成循环/线性卷积 c_k = sum_{i=0..k} a_i b_{k-i}，用 NTT 在
// 模 p = 998244353 = 119*2^23 + 1（原根 g = 3）下做长度为 2 的幂的 DFT，
// 点值相乘后逆变换。因真实系数 < p，模意义下的结果就是精确整数值，无需 CRT。
// 复杂度 O((n+m) log(n+m)) 时间，O(n+m) 空间。
//
// 公式自推（不是抄题解）
// ---------------------------------------------------------------------------
// 1) 设 A(x)=sum_{i=0..n} a_i x^i，B(x)=sum_{j=0..m} b_j x^j，
//    乘积 C(x)=A(x)B(x)=sum_{k=0..n+m} c_k x^k，
//    比较 x^k 的系数得  c_k = sum_{i+j=k} a_i b_j = sum_{i=0..k} a_i b_{k-i}
//    （i<0 或 i>n 时令 a_i=0，j>m 时令 b_j=0）。
// 2) 取长度 N = 2^t >= n+m+1。DFT_N 在 F_p 上定义为
//        Ahat_j = sum_{i=0..N-1} a_i * w^{ij},   w = g^{(p-1)/N},
//    其中 w 是 N 次本原单位根（N | p-1，因为 p-1 = 2^23 * 119 且 N <= 2^18）。
// 3) 关键等式（循环卷积定理）：对 Ĉ_j = Â_j * B̂_j 做逆变换
//        c'_k = (1/N) * sum_j Ĉ_j w^{-kj}
//             = (1/N) * sum_j sum_{i,l} a_i b_l w^{j(i+l-k)}
//             = sum_{i+l ≡ k (mod N)} a_i b_l
//    （内层对 j 求和只有在 i+l ≡ k mod N 时为 N，否则为 0，等比级数求和）。
//    因为 deg C = n+m <= N-1，循环卷绕不会发生，c'_k 就是 c_k mod p。
// 4) 为什么“mod p”不丢信息：题面保证 0 <= a_i, b_i <= 9，于是
//        0 <= c_k <= 9*9*(min(n,m)+1) <= 81*100001 = 8,100,081 < p.
//    每个 c_k 本来就落在 [0, p) 内，取模后仍是它自己，故单模 NTT 得精确整数。
//    （若系数不受此约束，才需要多模 CRT 或 FFT 拆分；此处不做的理由即上式。）
// 5) 逆变换用 w^{-1} = g^{(p-1) - (p-1)/N}（实现里直接对 wlen 求逆元）
//    并乘 N^{-1} = N^{p-2} mod p。
//
// 关于边界：本程序不做任何 clamp。若输入违反题面约束（系数越界导致某个 c_k >= p），
// 下面的 assert 会直接失败而不是静默输出错值——这是刻意的“测得到就炸”策略。
// ---------------------------------------------------------------------------

#include <bits/stdc++.h>

using namespace std;

static const int MOD = 998244353;      // 119 * 2^23 + 1，NTT 友好素数
static const int PRIMITIVE_ROOT = 3;   // 3 是模 MOD 的原根

// 快速幂：b^e mod MOD。e 用 long long，移位只有 >>1，不存在 >=32 位移。
static int mod_pow(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    if (b < 0) b += MOD;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

// 原地 NTT。invert=false 为正向变换（w = g^{(p-1)/n}），true 为逆变换。
static void ntt(vector<int> &a, bool invert) {
    const int n = (int)a.size();
    // 位反转置换
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    // 蝶形
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = mod_pow(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = mod_pow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            const int half = len >> 1;
            for (int k = 0; k < half; ++k) {
                const int u = a[i + k];
                const int v = (int)(w * a[i + k + half] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + k] = x;
                a[i + k + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        const int n_inv = mod_pow(n, MOD - 2);   // n <= 2^18，与 MOD 互素
        for (int i = 0; i < n; ++i) a[i] = (int)((long long)a[i] * n_inv % MOD);
    }
}

// ------------------------------- 快速 I/O -------------------------------
static char in_buf[1 << 23];
static size_t in_pos = 0, in_len = 0;

static int read_char() {
    if (in_pos >= in_len) {
        in_len = fread(in_buf, 1, sizeof(in_buf), stdin);
        in_pos = 0;
        if (in_len == 0) return -1;
    }
    return (int)(unsigned char)in_buf[in_pos++];
}

static bool read_int(int &out) {
    int c = read_char();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = read_char();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = read_char();
    }
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = read_char();
    }
    out = (int)(neg ? -v : v);
    return true;
}

static char out_buf[1 << 22];
static size_t out_pos = 0;

static void flush_out() {
    if (out_pos > 0) {
        fwrite(out_buf, 1, out_pos, stdout);
        out_pos = 0;
    }
}

static void write_char(char ch) {
    if (out_pos + 1 >= sizeof(out_buf)) flush_out();
    out_buf[out_pos++] = ch;
}

static void write_int(int x) {
    if (out_pos + 16 >= sizeof(out_buf)) flush_out();
    if (x == 0) {
        out_buf[out_pos++] = '0';
        return;
    }
    if (x < 0) {
        out_buf[out_pos++] = '-';
        x = -x;                      // |x| < 2^31，int 取反安全
    }
    char tmp[12];
    int t = 0;
    while (x > 0) {
        tmp[t++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (t > 0) out_buf[out_pos++] = tmp[--t];
}

int main() {
    int n = 0, m = 0;
    if (!read_int(n) || !read_int(m)) return 0;

    vector<int> a(n + 1), b(m + 1);
    int max_a = 0, max_b = 0;
    for (int i = 0; i <= n; ++i) {
        read_int(a[i]);
        assert(a[i] >= 0);              // 题面保证 0 <= 系数 <= 9；负系数不在契约内
        if (a[i] > max_a) max_a = a[i];
    }
    for (int i = 0; i <= m; ++i) {
        read_int(b[i]);
        assert(b[i] >= 0);
        if (b[i] > max_b) max_b = b[i];
    }

    // 单模精确性校验：c_k <= max_a * max_b * (min(n,m)+1) 必须 < MOD，
    // 否则模意义下会回绕、结果就是错的，此时直接断言失败（不做静默截断）。
    {
        const __int128 bound = (__int128)max_a * (__int128)max_b *
                               (__int128)(min(n, m) + 1);
        assert(bound < (__int128)MOD);
    }

    int len = 1;
    while (len < n + m + 1) len <<= 1;   // len <= 262144 = 2^18

    a.resize(len);
    b.resize(len);

    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < len; ++i) a[i] = (int)((long long)a[i] * b[i] % MOD);
    ntt(a, true);

    for (int i = 0; i <= n + m; ++i) {
        if (i) write_char(' ');
        write_int(a[i]);
    }
    write_char('\n');
    flush_out();
    return 0;
}
