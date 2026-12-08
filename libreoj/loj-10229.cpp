#include <cstdio>
#include <vector>
using namespace std;

// 10229 「一本通 6.6 例 4」古代猪文 (SDOI 2010)
// 答案 = G^P mod 999911659, 其中 P = sum_{d|N} C(N,d)。
// p = 999911659 为素数, p-1 = 999911658 = 2*3*4679*35617。
// 用 Lucas 分别求 P mod 每个素因子, CRT 合成 P mod (p-1), 再快速幂。
// 注意 G % p == 0 时答案直接为 0（P>=1 恒成立）。

typedef long long ll;
static const ll P_MOD = 999911659LL;
static const int QS[4] = {2, 3, 4679, 35617};

static ll pw(ll a, ll e, ll m) {
    a %= m;
    ll r = 1 % m;
    while (e > 0) {
        if (e & 1) r = r * a % m;
        a = a * a % m;
        e >>= 1;
    }
    return r;
}

struct Lucas {
    int q;
    vector<ll> fact, invfact;
    void init(int q_) {
        q = q_;
        fact.assign(q, 1);
        for (int i = 1; i < q; ++i) fact[i] = fact[i - 1] * i % q;
        invfact.assign(q, 1);
        invfact[q - 1] = pw(fact[q - 1], q - 2, q);
        for (int i = q - 1; i >= 1; --i) invfact[i - 1] = invfact[i] * i % q;
    }
    ll C(ll n, ll k) const {                 // n,k < q
        if (k < 0 || k > n) return 0;
        return fact[n] * invfact[k] % q * invfact[n - k] % q;
    }
    ll go(ll n, ll k) const {                // Lucas 定理
        ll r = 1;
        while (n > 0 || k > 0) {
            r = r * C(n % q, k % q) % q;
            if (!r) return 0;
            n /= q; k /= q;
        }
        return r;
    }
};

int main() {
    ll N, G;
    if (scanf("%lld %lld", &N, &G) != 2) return 0;
    if (G % P_MOD == 0) { printf("0\n"); return 0; }

    vector<ll> divs;                          // N 的所有正约数
    for (ll i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            divs.push_back(i);
            if (i != N / i) divs.push_back(N / i);
        }
    }

    Lucas luc[4];
    ll residue[4];
    for (int t = 0; t < 4; ++t) {
        luc[t].init(QS[t]);
        ll s = 0;
        for (ll d : divs) s = (s + luc[t].go(N, d)) % QS[t];
        residue[t] = s;
    }

    // CRT: x ≡ residue[t] (mod QS[t])，模数两两互素
    ll M = 1;
    for (int t = 0; t < 4; ++t) M *= QS[t];   // = 999911658
    ll Pexp = 0;
    for (int t = 0; t < 4; ++t) {
        ll Mi = M / QS[t];
        ll inv = pw(Mi % QS[t], QS[t] - 2, QS[t]);
        Pexp = (Pexp + (__int128)residue[t] * Mi % M * inv) % M;
    }
    printf("%lld\n", pw(G % P_MOD, Pexp, P_MOD));
    return 0;
}
