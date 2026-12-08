// LOJ #174 二项卷积：c_k = sum_i C(k,i) a_i b_{k-i} mod M，M 任意
// 朴素 O(nm)；组合数用 CRT + p-adic（阶乘单位部分）逐对计算，支持任意 M
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

static ll exgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}
static ll modinv(ll a, ll m) {
    ll x, y;
    exgcd(((a % m) + m) % m, m, x, y);
    x %= m; if (x < 0) x += m;
    return x;
}

int main() {
    int n, m;
    ll M;
    if (scanf("%d %d %lld", &n, &m, &M) != 3) return 0;
    vector<ll> a(n + 1), b(m + 1);
    for (int i = 0; i <= n; i++) scanf("%lld", &a[i]);
    for (int i = 0; i <= m; i++) scanf("%lld", &b[i]);
    int N = n + m;
    // 分解 M = prod q_j
    vector<ll> qs;
    {
        ll t = M;
        for (ll p = 2; p * p <= t; p++) {
            if (t % p == 0) {
                ll q = 1;
                while (t % p == 0) { t /= p; q *= p; }
                qs.push_back(q);
            }
        }
        if (t > 1) qs.push_back(t);
    }
    vector<ll> cur(N + 1, 0), modcur(N + 1, 0);
    ll mcur = 1;
    vector<ll> V(N + 1), U(N + 1), iU(N + 1);
    for (ll q : qs) {
        // 找 p 与 e：q = p^e
        ll p = q;
        for (ll d = 2; d * d <= p; d++) if (p % d == 0) { p = d; break; }
        int e = 0; { ll t = q; while (t > 1) { t /= p; e++; } }
        V[0] = 0; U[0] = 1;
        for (int x = 1; x <= N; x++) {
            int r = x, cnt = 0;
            while (r % p == 0) { r /= p; cnt++; }
            V[x] = V[x - 1] + cnt;
            U[x] = (ll)U[x - 1] * r % q;
        }
        for (int x = 0; x <= N; x++) iU[x] = modinv(U[x], q);
        vector<ll> pw(e + 1);
        pw[0] = 1;
        for (int i = 1; i <= e; i++) pw[i] = pw[i - 1] * p % q;
        vector<ll> res(N + 1, 0);
        for (int k = 0; k <= N; k++) {
            int ilo = max(0, k - m), ihi = min(k, n);
            ll s = 0;
            for (int i = ilo; i <= ihi; i++) {
                int v = V[k] - V[i] - V[k - i];
                if (v >= e) continue;
                ll coef = pw[v] * U[k] % q * iU[i] % q * iU[k - i] % q;
                ll term = (a[i] % q) * (b[k - i] % q) % q;
                s += term * coef % q;
                if (s >= q) s -= q;
            }
            res[k] = s % q;
        }
        // 增量 CRT
        if (mcur == 1) { cur = res; modcur.assign(N + 1, q); mcur = q; }
        else {
            ll invm = modinv(mcur % q, q);
            for (int k = 0; k <= N; k++) {
                ll t = (res[k] - cur[k] % q + q) % q * invm % q;
                cur[k] = cur[k] + mcur * t;
                modcur[k] = mcur * q;
            }
            mcur *= q;
        }
    }
    for (int k = 0; k <= N; k++) {
        if (k) printf(" ");
        printf("%lld", cur[k]);
    }
    printf("\n");
    return 0;
}
