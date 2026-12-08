// LOJ 2075 「JSOI2016」位运算
//
// 题意：R 的二进制为 S 重复 K 次。求从 [0,R) 中选 N 个互不相同的整数、
//       异或和为 0 的方案数（不计顺序）mod 1e9+7。
//
// 做法：
//   1) 设 H(c) = [0,R) 中有序 c 元组（允许重复）异或和为 0 的个数。
//      逐位 DP：状态 = c 个数中「前缀仍与 R 的前缀相等（tight）」的下标集合掩码。
//        - R 该位为 0：tight 的位置只能填 0，保持 tight；
//        - R 该位为 1：tight 的位置可填 1（保持 tight）或填 0（从此解除 tight）；
//        - 已解除 tight 的位置任填 0/1。
//      异或为 0 ⇔ 每一位上 1 的个数为偶数。若解除 tight 的位置有 m 个，
//      它们共有 2^{m-1} 种填法满足奇偶（m=0 时需定死的 1 的个数为偶）。
//      转移矩阵是「子集三角」的（新掩码 ⊆ 旧掩码）：M[旧][新]，故矩阵乘法
//      只需枚举 S ⊆ U ⊆ T，复杂度 4^c。按行向量约定（dp 右乘），一块 S 的
//      转移矩阵 B = M_{s_0} M_{s_1} ... M_{s_{L-1}}，K 块即 B^K，
//      H(c) = (B^K)[full][0]（结束时必须全部解除 tight，否则等于 R）。
//   2) 计数「互不相同」：对 {0..N-1} 的所有集合划分 π 做 Möbius 反演：
//        #(互不相同的有序 N 元组, 异或和 0)
//          = Σ_π μ(π) * R^{偶数大小块数} * H(奇数大小块数),
//        μ(π) = Π_{B∈π} (-1)^{|B|-1} (|B|-1)! .
//      （块内元素取值相同 ⇒ 偶大小块异或抵消，奇大小块各贡献一次取值。）
//   3) 每个集合恰好被 N! 个有序排列计数，答案 = 上式 / N!。
//
// 复杂度：O( (|S| + log K) * Σ_{c=2..N} 4^c + Bell(N)*N )，远小于限制。

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

struct Mat {
    int n;
    vector<int> a;
    Mat() : n(0) {}
    explicit Mat(int n_) : n(n_), a((size_t)n_ * (size_t)n_, 0) {}
    inline int &at(int i, int j) { return a[(size_t)i * n + j]; }
    inline int at(int i, int j) const { return a[(size_t)i * n + j]; }
};

// C = A * B；两者均满足 a[i][j] 可能非零仅当 j 是 i 的子集（j ⊆ i）。
// 因为状态转移只让 tight 集合变小（新 ⊆ 旧），矩阵天然是「子集三角」的。
static Mat mulTri(const Mat &A, const Mat &B) {
    const int n = A.n;
    Mat C(n);
    for (int T = 0; T < n; ++T) {
        for (int U = T;; U = (U - 1) & T) {
            const int av = A.at(T, U);
            if (av) {
                for (int S = U;; S = (S - 1) & U) {
                    const int bv = B.at(U, S);
                    if (bv) {
                        int &cc = C.at(T, S);
                        cc = (int)((cc + (long long)av * bv) % MOD);
                    }
                    if (S == 0) break;
                }
            }
            if (U == 0) break;
        }
    }
    return C;
}

static Mat matPow(Mat base, long long e) {
    const int n = base.n;
    Mat r(n);
    for (int i = 0; i < n; ++i) r.at(i, i) = 1;
    while (e > 0) {
        if (e & 1LL) r = mulTri(r, base);
        e >>= 1;
        if (e) base = mulTri(base, base);
    }
    return r;
}

// 单个二进制位（R 的该位为 bit）在 c 个变元上的转移矩阵。
// 行 = 旧 tight 掩码，列 = 新 tight 掩码（新掩码 ⊆ 旧掩码，故「列 ⊆ 行」）。
// M[oldTight][newTight] += ways。
static Mat bitMatrix(int c, int bit, const int *pow2) {
    const int n = 1 << c;
    Mat M(n);
    for (int T = 0; T < n; ++T) {
        const int m = c - __builtin_popcount((unsigned)T);  // 已解除 tight 的个数
        if (bit == 0) {
            // tight 的位置只能填 0 并保持 tight；没有新的解除。
            const int w = (m == 0) ? 1 : pow2[m - 1];
            M.at(T, T) = (int)((M.at(T, T) + w) % MOD);
        } else {
            // tight 的位置：填 1 保持 tight，或填 0 解除；T' = 保持 tight 的子集。
            if (m == 0) {
                for (int U = T;; U = (U - 1) & T) {
                    if ((__builtin_popcount((unsigned)U) & 1) == 0)
                        M.at(T, U) = (int)((M.at(T, U) + 1) % MOD);
                    if (U == 0) break;
                }
            } else {
                const int w = pow2[m - 1];
                for (int U = T;; U = (U - 1) & T) {
                    M.at(T, U) = (int)((M.at(T, U) + w) % MOD);
                    if (U == 0) break;
                }
            }
        }
    }
    return M;
}

// H(c)：有序 c 元组（元素在 [0,R)）异或和为 0 的个数。
static int countXorZero(int c, long long K, const string &S, const int *pow2) {
    const int n = 1 << c;
    Mat B(n);
    for (int i = 0; i < n; ++i) B.at(i, i) = 1;
    for (size_t i = 0; i < S.size(); ++i) {
        Mat M = bitMatrix(c, S[i] - '0', pow2);
        B = mulTri(B, M);  // 行向量右乘：高位先处理
    }
    B = matPow(B, K);
    return B.at(n - 1, 0);
}

static long long modPow(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static int sizes_[8];  // 集合划分各块大小
static long long coeff[8][8];

static void enumPartitions(int N, int i, int nb) {
    if (i == N) {
        long long mu = 1;
        int odd = 0;
        for (int b = 0; b < nb; ++b) {
            const int s = sizes_[b];
            if (s & 1) ++odd;
            if (s > 1) {
                long long f = 1;
                for (int t = 2; t < s; ++t) f *= t;  // (s-1)!
                mu *= f;
                if ((s & 1) == 0) mu = -mu;          // (-1)^{s-1}
            }
        }
        coeff[nb][odd] += mu;
        return;
    }
    for (int b = 0; b < nb; ++b) {
        sizes_[b]++;
        enumPartitions(N, i + 1, nb);
        sizes_[b]--;
    }
    sizes_[nb] = 1;
    enumPartitions(N, i + 1, nb + 1);
    sizes_[nb] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long K;
    string S;
    if (!(cin >> N >> K)) return 0;
    cin >> S;

    int pow2[8];
    pow2[0] = 1;
    for (int i = 1; i < 8; ++i) pow2[i] = (int)((long long)pow2[i - 1] * 2 % MOD);

    // R mod MOD：R = S 重复 K 次
    const int L = (int)S.size();
    long long sv = 0;
    for (char ch : S) sv = (sv * 2 + (ch - '0')) % MOD;
    long long t = modPow(2, L);  // 2^L
    long long Rmod = 0;
    for (long long i = 0; i < K; ++i) Rmod = (Rmod * t + sv) % MOD;

    // H(c)
    vector<long long> H(N + 1, 0);
    H[0] = 1;
    H[1] = 1;  // 唯一：0（R ≥ 1 恒成立）
    for (int c = 2; c <= N; ++c) H[c] = countXorZero(c, K, S, pow2);

    // 集合划分系数
    memset(coeff, 0, sizeof(coeff));
    memset(sizes_, 0, sizeof(sizes_));
    enumPartitions(N, 0, 0);

    // 有序且互不相同的元组数
    long long D = 0;
    for (int b = 1; b <= N; ++b) {
        for (int c = 0; c <= b; ++c) {
            if (!coeff[b][c]) continue;
            long long term = (coeff[b][c] % MOD + MOD) % MOD;
            term = term * modPow(Rmod, b - c) % MOD;
            term = term * H[c] % MOD;
            D = (D + term) % MOD;
        }
    }

    // 除以 N!
    long long fact = 1;
    for (int i = 2; i <= N; ++i) fact = fact * i % MOD;
    long long ans = D * modPow(fact, MOD - 2) % MOD;

    cout << ans % MOD << "\n";
    return 0;
}
