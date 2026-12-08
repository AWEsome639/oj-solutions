// loj-2833 「JOISC 2018 Day 1」帐篷
// 题意：H 行 W 列的格子放帐篷，每顶帐篷有一个朝向。同一列若有两顶，上面那顶
//       必须朝南、下面那顶必须朝北；同一行若有两顶，左边朝东、右边朝西。
//       求至少放一顶帐篷的合法方案数 mod 1e9+7。H,W <= 3000。
// 做法：任一帐篷的朝向只能由"所在行是否恰有 2 顶"或"所在列是否恰有 2 顶"决定，
//       两者不能同时成立（否则同一顶既要朝南北又要朝东西）。
//       于是整个方案唯一分解为三类互不相交的"块"，块与块不共行也不共列：
//         · 横向对：占 1 行 2 列，2 顶帐篷，朝向唯一；
//         · 纵向对：占 2 行 1 列，2 顶帐篷，朝向唯一；
//         · 孤立的单顶：占 1 行 1 列，4 种朝向。
//       （若两个单顶同行则它们其实构成横向对，故分解无重复。）
//       令 g[i][j] = 用恰好指定的 i 行、j 列摆满块（每行每列都被用到）的方案数。
//       看第 i 行所在的块：横向对（另需 2 列）、单顶（另需 1 列）、
//       纵向对（另需 1 行 1 列），得
//         g[i][j] = C(j,2)·g[i-1][j-2] + 4j·g[i-1][j-1] + (i-1)j·g[i-2][j-1]。
//       答案（含空方案）= Σ_i Σ_j C(H,i) C(W,j) g[i][j]，减去空方案 1。
//       滚动两行，O(HW)。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static const long long MOD = 1000000007LL;

static vector<long long> fact, invfact;

static long long modpow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

static long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

int main() {
    int H, W;
    if (scanf("%d %d", &H, &W) != 2) return 0;
    int N = max(H, W);
    fact.assign(N + 1, 1);
    invfact.assign(N + 1, 1);
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[N] = modpow(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    // C(W, j) 与 C2[j]=C(j,2) 预先算好
    vector<long long> bw(W + 1), c2(W + 1, 0);
    for (int j = 0; j <= W; j++) bw[j] = C(W, j);
    for (int j = 2; j <= W; j++) c2[j] = (long long)j * (j - 1) / 2 % MOD;

    vector<long long> im2(W + 1, 0);  // g[i-2]
    vector<long long> im1(W + 1, 0);  // g[i-1]
    vector<long long> cur(W + 1, 0);
    im1[0] = 1;  // g[0][0] = 1

    long long total = 1;  // i=0 的贡献：C(H,0)*C(W,0)*g[0][0] = 1
    for (int i = 1; i <= H; i++) {
        fill(cur.begin(), cur.end(), 0);
        // 非零范围：j 在 [ceil(i/2), 2i] 之间（每行最多覆盖 2 列，每列最多覆盖 2 行）
        int jlo = max(0, (i + 1) / 2);
        int jhi = min(W, 2 * i);
        for (int j = jlo; j <= jhi; j++) {
            long long v = 0;
            if (j >= 2 && im1[j - 2]) v += c2[j] * im1[j - 2] % MOD;
            if (j >= 1) {
                if (im1[j - 1]) v += 4LL * j % MOD * im1[j - 1] % MOD;
                if (im2[j - 1]) v += (long long)(i - 1) * j % MOD * im2[j - 1] % MOD;
            }
            cur[j] = v % MOD;
        }
        long long acc = 0;
        for (int j = jlo; j <= jhi; j++) {
            if (cur[j]) acc += bw[j] * cur[j] % MOD;
        }
        acc %= MOD;
        total = (total + C(H, i) * acc) % MOD;
        // 滚动
        im2.swap(im1);
        im1.swap(cur);
    }
    long long ans = (total - 1 + MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
