// UOJ #696 【候选队互测2022】理论复杂度
// ans(x) = (prod_{i<r} 1/(1-x^i)) * sum_{t>=0} x^{rt} C_t^2 ,  C_t = prod_{i<=t} 1/(1-x^i)
// C_t - C_{t-1} = x^t C_t  =>  sum_t x^{rt}C_t^2 = 1/(1-x^r) sum_m x^{rm}(C_m^2-C_{m-1}^2)
// sqrt decomposition on m at B:
//   m<=B : knapsack, start from C_{r-1}, multiply by (1-x^m)^{-2} one pass each, accumulate x^{rm}
//   m> B : C_m^2 = C_B^2 * prod_{B<i<=m}(1-x^i)^{-2}; level-DP over (parts, degree) -> U,
//          ans = Acc + (C_{r-1}C_B^2) * U   (one NTT)
// complexity: O(N*B) + O(N^2/B)  ~  O(N sqrt N)
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static const int MOD = 998244353;
static const int PROOT = 3;

static long long pw(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        long long wlen = invert ? pw(PROOT, MOD - 1 - (MOD - 1) / len)
                                : pw(PROOT, (MOD - 1) / len);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int k = 0; k < half; k++) {
                int u = a[i + k];
                int v = (int)(w * a[i + k + half] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + k] = x;
                a[i + k + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        long long ninv = pw(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)(a[i] * ninv % MOD);
    }
}

// c[k] = sum a[i]b[k-i], k<=need
static void convolve_trunc(const vector<int>& a, const vector<int>& b, int need, vector<int>& out) {
    int la = (int)a.size(), lb = (int)b.size();
    int n = 1;
    while (n < la + lb - 1) n <<= 1;
    vector<int> fa(a), fb(b);
    fa.resize(n); fb.resize(n);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    int lim = min(need, (int)fa.size() - 1);
    out.assign(lim + 1, 0);
    for (int i = 0; i <= lim; i++) out[i] = fa[i];
}

int main(int argc, char** argv) {
    int N, r;
    if (scanf("%d %d", &N, &r) != 2) return 1;
    if (N < 1 || N > 500000) abort();   // 题面 N<=500000：超限直接 abort，不做越界读写
    if (r < 1) abort();

    int Btarget = (int)(sqrt((double)N) + 0.5);
    if (Btarget < 1) Btarget = 1;
    if (argc >= 2) {                       // 测试用：强制 B
        int b = atoi(argv[1]);
        if (b > 0) Btarget = b;
    }
    int Mmax = N / r;                      // x^{rm} <= x^N
    int B = min(Btarget, Mmax);

    // ---- P = C_{r-1} ----
    vector<int> P(N + 1, 0);
    P[0] = 1;
    for (int v = 1; v < r && v <= N; v++)
        for (int k = v; k <= N; k++) {
            int x = P[k] + P[k - v];
            if (x >= MOD) x -= MOD;
            P[k] = x;
        }

    // ---- part A: m = 0..B ----
    vector<int> Acc(P);                    // m=0 term: C_{r-1}C_0^2
    for (int m = 1; m <= B; m++) {
        int lim = N - r * m;               // 只需系数 <= lim（后续 shift 更大）
        for (int k = m; k <= lim; k++) {   // in-place * (1-x^m)^{-2}
            long long val = P[k] + 2LL * P[k - m];
            if (k >= 2 * m) val -= P[k - 2 * m];
            val %= MOD;
            if (val < 0) val += MOD;
            P[k] = (int)val;
        }
        int sh = r * m;
        for (int k = 0; k <= lim; k++) {
            int x = Acc[k + sh] + P[k];
            if (x >= MOD) x -= MOD;
            Acc[k + sh] = x;
        }
    }

    if (B >= Mmax) {                       // 没有 m>B 的部分
        for (int i = 1; i <= N; i++) printf("%d%c", Acc[i], i == N ? '\n' : ' ');
        return 0;
    }

    // E = C_{r-1} C_B^2 = P（只有 <= N-rB 的系数可靠；U 的最低次 >= rB，故安全）
    vector<int> E(N + 1, 0);
    for (int k = 0; k <= N - r * B; k++) E[k] = P[k];

    // ---- part B: level DP for U = sum_{m>B} x^{rm} prod_{B<i<=m}(1-x^i)^{-2} ----
    int rB = r * B;
    int Imax = (N - rB) / (B + 1);         // 每个部分 >= B+1
    vector<int> U(N + 1, 0);
    if (Imax >= 0) {
        int K = Imax + r + 1;              // ring buffer: lookahead <= Imax+r
        vector<int> buf((size_t)K * (Imax + 1), 0);
        for (int c = 0; c <= N; c++) {
            int rem = N - c - rB;
            if (rem < 0) break;
            int Ic = min(Imax, rem / B);
            if (Ic < 0) continue;
            int* col = &buf[(size_t)(c % K) * (Imax + 1)];
            long long pre = 0, run = 0;    // run = 二阶前缀和
            for (int i = 0; i <= Ic; i++) {
                int raw = col[i];              // 状态 T[i][c] 本身：贡献到 U
                int deg = c + i * B + rB;      // <= N
                int x = U[deg] + raw; if (x >= MOD) x -= MOD; U[deg] = x;
                pre += raw;    if (pre >= MOD) pre -= MOD;
                run += pre;    if (run >= MOD) run -= MOD;
                long long val = run;           // T[i][c+i+r]
                if (c == 0) { val += (i + 1); val %= MOD; }
                int tc = c + i + r;
                if (tc + (long long)i * B + rB <= N) {   // 只推有用的状态
                    int* dst = &buf[(size_t)(tc % K) * (Imax + 1)];
                    int y = dst[i] + (int)val; if (y >= MOD) y -= MOD; dst[i] = y;
                }
                col[i] = 0;
            }
        }
    }

    vector<int> conv;
    convolve_trunc(E, U, N, conv);
    vector<int> ans(N + 1, 0);
    for (int i = 0; i <= N; i++) {
        long long v = Acc[i];
        if (i < (int)conv.size()) v += conv[i];
        ans[i] = (int)(v % MOD);
    }
    for (int i = 1; i <= N; i++) printf("%d%c", ans[i], i == N ? '\n' : ' ');
    return 0;
}
