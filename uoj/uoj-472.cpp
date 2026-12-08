// UOJ #472 【CTS2019】随机立方体
// 普通题（标准输入输出），无交互、无 SPJ。
//
// 记 X = 极大格子个数，a_i = E[C(X,i)]。极大格子的三维坐标两两不同，
// 且 X <= N0 = min(n,m,l)。
// 对固定的一组 i 个三坐标互异的格子，它们全部极大的概率为
//     P_i = prod_{j=1..i} 1/M_j,   M_j = j^2 - (n+m+l) j + (nm+nl+ml),
// 故 a_i = C(n,i)C(m,i)C(l,i)(i!)^2 P_i
//        = n!m!l! * q_i / ( i! (n-i)! (m-i)! (l-i)! ),  q_i = 1/prod_{j<=i}M_j.
// 二项式反演 f_k = sum_{i=k..N0} (-1)^{i-k} C(i,k) a_i
//        = (n!m!l!/k!) * sum_{i=k..N0} (-1)^{i-k} q_i /
//              ((i-k)!(n-i)!(m-i)!(l-i)!).
#include <cstdio>
#include <algorithm>

typedef long long ll;
const int MOD = 998244353;

static const int MAXN = 5000005;
static int fact[MAXN], invfact[MAXN], pref[MAXN];

static ll pw(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    if (b < 0) b += MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static int qn[16], qm[16], ql[16], qk[16];
    int mx = 0;
    for (int t = 0; t < T; ++t) {
        if (scanf("%d %d %d %d", &qn[t], &qm[t], &ql[t], &qk[t]) != 4) return 0;
        mx = std::max(mx, std::max(qn[t], std::max(qm[t], ql[t])));
    }
    fact[0] = 1;
    for (int i = 1; i <= mx; ++i) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[mx] = (int)pw(fact[mx], MOD - 2);
    for (int i = mx; i >= 1; --i) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);

    for (int t = 0; t < T; ++t) {
        int n = qn[t], m = qm[t], l = ql[t], k = qk[t];
        int N0 = std::min(n, std::min(m, l));
        if (k > N0) { puts("0"); continue; }

        ll base = (ll)n * m + (ll)n * l + (ll)m * l;   // <= 7.5e13, exact
        ll S = (ll)n + m + l;

        pref[0] = 1;
        for (int j = 1; j <= N0; ++j) {
            ll M = (ll)j * j - S * j + base;           // exact, positive
            M %= MOD;
            if (M < 0) M += MOD;
            pref[j] = (int)((ll)pref[j - 1] * M % MOD);
        }

        ll q = pw(pref[N0], MOD - 2);                  // 1 / prod_{j<=N0} M_j
        ll sum = 0;
        for (int i = N0; i >= k; --i) {
            ll term = q * invfact[i - k] % MOD;
            term = term * invfact[n - i] % MOD;
            term = term * invfact[m - i] % MOD;
            term = term * invfact[l - i] % MOD;
            if ((i - k) & 1) { sum -= term; if (sum < 0) sum += MOD; }
            else             { sum += term; if (sum >= MOD) sum -= MOD; }
            ll M = (ll)i * i - S * i + base;
            M %= MOD;
            if (M < 0) M += MOD;
            q = q * M % MOD;                            // q_i -> q_{i-1}
        }

        ll ans = sum * fact[n] % MOD * fact[m] % MOD * fact[l] % MOD * invfact[k] % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
