// UOJ #498 新年的追逐战
// 标准 IO + main（附件无 .h / grader.cpp）
// 期望连通块数 * 2^{sum C(m_k,2)} mod 998244353
//
// 推导：
//   对图 G 记 C(G)=连通块数, i(G)=孤立点数, S(G)=C-i（有边的块数）,
//   a(G)=有边且非二分的块数, b(G)=有边且二分的块数, S=a+b。
//   张量积（只依赖连通性/二分性）：
//     (1) 孤立: (u,v) 孤立 <=> deg_P(u)*deg_Q(v)==0
//     (2) 连通: 两块之积 至少一方非二分 -> 1 块；都二分 -> 2 块
//         => a(PxQ)=a_P*a_Q（两块非二分 -> 含奇圈，故非二分；可乘！）
//            b(PxQ)=b_P*S_Q + S_P*b_Q
//            S(PxQ)=a+b = S_P*S_Q + b_P*b_Q
//     (3) 二分: 只要有一个因子二分，积就二分（按该因子着色）；
//         两因子都非二分 -> 各取奇圈，积里出现长 lcm(p,q) 的奇圈 -> 非二分。
//   **注意**：旧版写的 b(PxQ)=2 b_P b_Q 是错的 —— 非二分 x 二分 可以是二分
//   （反例 K2 x K3 = C6，一个二分块），所以 n>=3 的常数全错。
//   于是
//     i^(n) = prod N_k - prod(N_k - i_k)
//     a^(n) = prod a_j                （可乘）
//     b^(k) = b^(k-1) S_k + S^(k-1) b_k
//     S^(k) = a^(k) + b^(k)
//   每图统计量（对 m 个点的所有图求和）用 EGF 一次算全序列：
//     G(x)=sum 2^{C(n,2)} x^n/n! = exp(C(x))，Csum(m)/m! = [x^m] C(x)G(x)
//     col_n=sum_a C(n,a)2^{a(n-a)}, col(x)=exp(2x+2H(x)), H=log(col)/2 - x,
//     Dsum(m)/m!=[x^m]H(x)G(x)（连通二分计数 h_n = 2 ... 见下）
//     Isum(m)=m*2^{C(m,2)-(m-1)}
//     Asum(m)=Csum(m)-Isum(m)-Dsum(m)   （非二分、有边的块）
//   col 的求和用 2^{a(n-a)} = t^{n^2-a^2-(n-a)^2}（t=sqrt2=882049182）化成一次卷积。
//   实现：手写 NTT（预计算旋转因子，逆变换用倒转+缩放）、fps_inv（Newton）、fps_log。
#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

static const int MOD = 998244353;
static const int ROOT = 3;
static const int SQRT2 = 882049182;  // sqrt(2) mod 998244353

static int pw(int a, ll e) {
    a %= MOD;
    if (a < 0) a += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1LL) r = r * a % MOD;
        a = (ll)a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

static std::vector<std::vector<int>> WT;  // WT[lvl]: 该层旋转因子表

static void ntt_init(int maxLen) {
    WT.clear();
    WT.push_back(std::vector<int>());
    for (int len = 2; len <= maxLen; len <<= 1) {
        std::vector<int> t(len >> 1);
        int wl = pw(ROOT, (MOD - 1) / len);
        ll w = 1;
        for (int j = 0; j < (len >> 1); j++) {
            t[j] = (int)w;
            w = w * wl % MOD;
        }
        WT.push_back(t);
    }
}

static void ntt(std::vector<int>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    int lvl = 1;
    for (int len = 2; len <= n; len <<= 1, lvl++) {
        int h = len >> 1;
        const int* ws = WT[lvl].data();
        for (int i = 0; i < n; i += len) {
            for (int j = 0; j < h; j++) {
                int u = a[i + j];
                int v = (int)((ll)a[i + j + h] * ws[j] % MOD);
                int s = u + v;
                if (s >= MOD) s -= MOD;
                int d = u - v;
                if (d < 0) d += MOD;
                a[i + j] = s;
                a[i + j + h] = d;
            }
        }
    }
    if (inv) {
        std::reverse(a.begin() + 1, a.end());
        int ni = pw(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (ll)a[i] * ni % MOD;
    }
}

// 长度截断到 lim 的卷积
static std::vector<int> conv(std::vector<int> a, std::vector<int> b, int lim) {
    std::vector<int> r;
    if (lim <= 0 || a.empty() || b.empty()) return r;
    if ((int)a.size() > lim) a.resize(lim);
    if ((int)b.size() > lim) b.resize(lim);
    int need = (int)a.size() + (int)b.size() - 1;
    int sz = 1;
    while (sz < need) sz <<= 1;
    a.resize(sz);
    b.resize(sz);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < sz; i++) a[i] = (ll)a[i] * b[i] % MOD;
    ntt(a, true);
    if ((int)a.size() > lim) a.resize(lim);
    return a;
}

// 多项式求逆，前 n 项（Newton，每层 NTT 长度 2m）
static std::vector<int> fps_inv(const std::vector<int>& a, int n) {
    int m = 1;
    std::vector<int> b(1, pw(a[0], MOD - 2));
    while (m < n) {
        int m2 = m << 1;
        std::vector<int> fa(m2, 0), fb(m2, 0);
        for (int i = 0; i < m2 && i < (int)a.size(); i++) fa[i] = a[i];
        for (int i = 0; i < m; i++) fb[i] = b[i];
        ntt(fa, false);
        ntt(fb, false);
        std::vector<int> prod(m2);
        for (int i = 0; i < m2; i++) prod[i] = (ll)fa[i] * fb[i] % MOD;
        ntt(prod, true);
        // e = a*b-1 只有 >=m 的项；取 high 半段
        std::vector<int> f(m2, 0);
        for (int i = 0; i < m; i++) f[i] = prod[m + i];
        ntt(f, false);
        for (int i = 0; i < m2; i++) f[i] = (ll)f[i] * fb[i] % MOD;
        ntt(f, true);
        b.resize(m2, 0);
        for (int i = 0; i < m; i++) b[m + i] = f[i] ? MOD - f[i] : 0;
        m = m2;
    }
    b.resize(n);
    return b;
}

// 形式幂级数 log（a[0]==1），前 n 项；invnum[i]=1/i
static std::vector<int> fps_log(const std::vector<int>& a, int n, const std::vector<int>& invnum) {
    std::vector<int> res(n, 0);
    if (n <= 1) return res;
    int dn = (int)a.size() < n ? (int)a.size() : n;
    std::vector<int> da(dn - 1);
    for (int i = 1; i < dn; i++) da[i - 1] = (ll)i * a[i] % MOD;
    std::vector<int> iv = fps_inv(a, n);
    std::vector<int> q = conv(da, iv, n - 1);
    q.resize(n - 1, 0);
    for (int i = 1; i < n; i++) res[i] = (ll)q[i - 1] * invnum[i] % MOD;
    return res;
}

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<int> m(n);
    int M = 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &m[i]) != 1) return 0;
        if (m[i] > M) M = m[i];
    }
    int N = M + 1;
    {
        int mx = 1;
        while (mx < 2 * N) mx <<= 1;
        ntt_init(mx);
    }

    std::vector<int> fact(N + 1), invnum(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = (ll)fact[i - 1] * i % MOD;
    invnum[1] = 1;
    for (int i = 2; i <= N; i++) invnum[i] = (ll)(MOD - MOD / i) * invnum[MOD % i] % MOD;
    std::vector<int> invfact(N + 1);
    invfact[N] = pw(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) invfact[i - 1] = (ll)invfact[i] * i % MOD;

    // g[m] = 2^{C(m,2)}, pow2[i]=2^i, invpow2[i]=2^{-i}
    std::vector<int> g(N + 1), pow2(N + 1), invpow2(N + 1);
    g[0] = 1;
    pow2[0] = 1;
    invpow2[0] = 1;
    int inv2 = (MOD + 1) / 2;
    for (int i = 1; i <= N; i++) {
        pow2[i] = (ll)pow2[i - 1] * 2 % MOD;
        invpow2[i] = (ll)invpow2[i - 1] * inv2 % MOD;
        g[i] = (ll)g[i - 1] * pow2[i - 1] % MOD;  // C(m,2)-C(m-1,2)=m-1
    }

    // G(x) 的系数 gf
    std::vector<int> gf(N + 1);
    for (int i = 0; i <= M; i++) gf[i] = (ll)g[i] * invfact[i] % MOD;

    // C(x)=log G(x)
    std::vector<int> Cser = fps_log(gf, N, invnum);

    // Csum(m) = m! [x^m] C*G
    std::vector<int> CG = conv(Cser, gf, N);

    // col(x): col_n = sum_a C(n,a) 2^{a(n-a)} = n! t^{n^2} [x^n] A(x)^2
    std::vector<int> A(N);
    for (int i = 0; i <= M; i++) {
        int e = (int)((ll)i * i % (MOD - 1));
        // t^{-i^2}
        int ti = pw(SQRT2, (MOD - 1 - e) % (MOD - 1));
        A[i] = (ll)ti * invfact[i] % MOD;
    }
    std::vector<int> A2 = conv(A, A, N);
    A2.resize(N, 0);
    std::vector<int> colser(N);
    for (int i = 0; i <= M; i++) {
        int e = (int)((ll)i * i % (MOD - 1));
        colser[i] = (ll)pw(SQRT2, e) * A2[i] % MOD;
    }

    // H(x) = log(col(x))/2 - x
    std::vector<int> lc = fps_log(colser, N, invnum);
    std::vector<int> H(N, 0);
    for (int i = 1; i < N; i++) H[i] = (ll)lc[i] * inv2 % MOD;
    H[1] = (H[1] - 1 + MOD) % MOD;

    // Dsum(m) = m! [x^m] H*G
    std::vector<int> HG = conv(H, gf, N);

    std::vector<int> Csum(N, 0), Dsum(N, 0), Ssum(N, 0), Isum(N, 0), Asum(N, 0);
    for (int m2 = 1; m2 <= M; m2++) {
        Csum[m2] = (int)((ll)(m2 < (int)CG.size() ? CG[m2] : 0) * fact[m2] % MOD);
        Dsum[m2] = (int)((ll)(m2 < (int)HG.size() ? HG[m2] : 0) * fact[m2] % MOD);
        Isum[m2] = (ll)m2 * g[m2] % MOD * invpow2[m2 - 1] % MOD;
        Ssum[m2] = Csum[m2] - Isum[m2];
        if (Ssum[m2] < 0) Ssum[m2] += MOD;
        Asum[m2] = (int)(((ll)Ssum[m2] - Dsum[m2]) % MOD);
        if (Asum[m2] < 0) Asum[m2] += MOD;   // 非二分、有边的块数
    }

    // 答案：prod(G_k N_k) - prod(G_k N_k - Isum_k) + s_n
    int p1 = 1, p2 = 1;
    for (int i = 0; i < n; i++) {
        int mm = m[i];
        p1 = (ll)p1 * g[mm] % MOD * mm % MOD;
        int t = ((ll)g[mm] * mm - Isum[mm]) % MOD;
        if (t < 0) t += MOD;
        p2 = (ll)p2 * t % MOD;
    }
    // S^{k} = b^{k} + a^{k}
    //   a^{k} = prod a_j           （非二分块在张量积下可乘：非二分 x 非二分 含奇圈）
    //   b^{k} = b^{k-1} S_k + S^{k-1} b_k   （二分 x 二分 -> 2 块；二分 x 非二分 -> 1 块且二分）
    ll bsum = Dsum[m[0]], prodA = Asum[m[0]];
    ll Stot = (bsum + prodA) % MOD;
    for (int k = 1; k < n; k++) {
        int mm = m[k];
        ll nb = (bsum * Ssum[mm] + Stot * Dsum[mm]) % MOD;
        bsum = nb;
        prodA = prodA * Asum[mm] % MOD;
        Stot = (bsum + prodA) % MOD;
    }
    int ans = p1 - p2;
    if (ans < 0) ans += MOD;
    ans = (int)((ans + Stot) % MOD);
    printf("%d\n", ans);
    return 0;
}
