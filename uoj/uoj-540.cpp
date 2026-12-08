// UOJ #540 【统一省选2020】组合数问题
// 求 ( sum_{k=0}^n f(k) * x^k * C(n,k) ) mod p，其中 deg f = m <= min(n,1000)，p 不保证是质数。
//
// 做法：把 f(k) 换成下降幂基 f(k) = sum_j b_j * k^{\underline j}（k^i = sum_j S(i,j) k^{\underline j}，
// 用第二类 Stirling 数 O(m^2) 转移），再用恒等式
//     k^{\underline j} * C(n,k) = n^{\underline j} * C(n-j,k-j)
// 对 k 求和得
//     sum_k k^{\underline j} x^k C(n,k) = n^{\underline j} * x^j * (1+x)^{n-j}
// 于是答案为 sum_j b_j * n^{\underline j} * x^j * (1+x)^{n-j} (mod p)。
// 由于 p 可合数、(1+x) 未必可逆，不直接除：先算 A=(1+x)^{n-m}（快速幂，模 p 任意），
// 再用 (1+x)^{n-j} = A * (1+x)^{m-j} 递推得到。
// 复杂度 O(m^2 + m log n)，m<=1000，全程 long long（p<=1e9，乘积<=1e18 不溢出）。

#include <cstdio>
#include <vector>

typedef long long ll;

static ll N, X, P;

static ll mul(ll a, ll b) { return a * b % P; }

static ll pw(ll base, ll e) {
    ll r = 1 % P;
    base %= P;
    while (e > 0) {
        if (e & 1) r = mul(r, base);
        base = mul(base, base);
        e >>= 1;
    }
    return r;
}

int main() {
    int m = 0;
    if (scanf("%lld %lld %lld %d", &N, &X, &P, &m) != 4) return 0;
    if (m < 0) m = 0;

    std::vector<ll> a(m + 1, 0), b(m + 1, 0), s(m + 2, 0);
    for (int i = 0; i <= m; ++i) {
        ll v = 0;
        if (scanf("%lld", &v) != 1) v = 0;
        a[i] = v % P;
    }

    // s[j] = S(i,j) mod P，从 i=0 起逐行更新；同时把 a_i * S(i,j) 累加到 b[j]。
    s[0] = 1 % P;
    for (int i = 0; i <= m; ++i) {
        if (i > 0) {
            for (int j = m; j >= 0; --j) {
                ll prev = (j > 0) ? s[j - 1] : 0;
                s[j] = (prev + (ll)j % P * s[j]) % P;
            }
        }
        if (a[i] % P != 0) {
            for (int j = 0; j <= m; ++j) {
                if (s[j] != 0) b[j] = (b[j] + a[i] * s[j]) % P;
            }
        }
    }

    int jmax = (int)((ll)m < N ? (ll)m : N);
    ll y = (1 + X % P) % P;
    ll A = pw(y, N - jmax);  // (1+x)^{n-jmax}，指数非负

    std::vector<ll> yp(jmax + 1, 0), nf(jmax + 1, 0), xp(jmax + 1, 0);
    yp[0] = 1 % P;
    nf[0] = 1 % P;
    xp[0] = 1 % P;
    for (int j = 1; j <= jmax; ++j) {
        yp[j] = mul(yp[j - 1], y);
        nf[j] = mul(nf[j - 1], (N - j + 1) % P);
        xp[j] = mul(xp[j - 1], X % P);
    }

    ll ans = 0;
    for (int j = 0; j <= jmax; ++j) {
        ll t = b[j];
        t = mul(t, nf[j]);      // n^{\underline j}
        t = mul(t, xp[j]);      // x^j
        t = mul(t, A);          // (1+x)^{n-jmax}
        t = mul(t, yp[jmax - j]);  // (1+x)^{jmax-j}
        ans = (ans + t) % P;
    }

    printf("%lld\n", ans % P);
    return 0;
}
