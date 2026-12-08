// LOJ 561 「LibreOJ Round #9」CommonAnts 的调和数
// 一次修改 (p,x) 对询问 k 的贡献可闭式算出：设 g=gcd(p,k)，则
//   ans(k) += x * (k/g) * (p/g) * S2( floor(n / lcm(p,k)) )
// 其中 S2(t)=t(t+1)(2t+1)/6。
// 小 n 用筛法直接算出 a[] 再按询问求和；大 n 用上面的闭式逐询问累加。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

typedef long long ll;
static const ll MOD = 998244353;

static ll pw(ll b, ll e) { ll r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }

static ll inv6;

// S2(t) = t(t+1)(2t+1)/6 (mod)
static inline ll S2(ll t) {
    ll a = t % MOD, b = (t + 1) % MOD, c = (2 * (t % MOD) + 1) % MOD;
    return a * b % MOD * c % MOD * inv6 % MOD;
}

static inline ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    inv6 = pw(6, MOD - 2);
    ll n;
    int m, q;
    if (scanf("%lld %d %d", &n, &m, &q) != 3) return 0;
    // 按 p 合并 x
    vector<ll> pv; vector<ll> xv;
    {
        unordered_map<long long, int> idx;
        idx.reserve((size_t)m * 2 + 16);
        for (int i = 0; i < m; ++i) {
            ll p, x;
            scanf("%lld %lld", &p, &x);
            if (x == 0) continue;
            unordered_map<long long, int>::iterator it = idx.find(p);
            if (it == idx.end()) { idx[p] = (int)pv.size(); pv.push_back(p); xv.push_back(x % MOD); }
            else { xv[it->second] = (xv[it->second] + x) % MOD; }
        }
    }
    vector<ll> ks(q);
    for (int i = 0; i < q; ++i) scanf("%lld", &ks[i]);

    const ll SMALL = 3000000;
    if (n <= SMALL) {
        int N = (int)n;
        vector<int> a((size_t)N + 1, 0);
        for (size_t t = 0; t < pv.size(); ++t) {
            ll p = pv[t];
            if (xv[t] == 0 || p > n) continue;
            int X = (int)xv[t];
            ll c = 1;
            for (ll j = p; j <= n; j += p, ++c) {
                a[(size_t)j] = (int)((a[(size_t)j] + (ll)X * (c % MOD)) % MOD);
            }
        }
        // 按询问 k 去重计算
        vector<ll> uniq(ks);
        sort(uniq.begin(), uniq.end());
        uniq.erase(unique(uniq.begin(), uniq.end()), uniq.end());
        unordered_map<long long, ll> res;
        res.reserve(uniq.size() * 2 + 16);
        for (size_t t = 0; t < uniq.size(); ++t) {
            ll k = uniq[t];
            ll s = 0;
            ll j = 1;
            for (ll pos = k; pos <= n; pos += k, ++j) {
                if (a[(size_t)pos]) s = (s + j % MOD * a[(size_t)pos]) % MOD;
            }
            res[k] = s;
        }
        for (int i = 0; i < q; ++i) printf("%lld\n", res[ks[i]]);
    } else {
        // 闭式：逐询问累加所有 (p,x)
        vector<ll> uniq(ks);
        sort(uniq.begin(), uniq.end());
        uniq.erase(unique(uniq.begin(), uniq.end()), uniq.end());
        unordered_map<long long, ll> res;
        res.reserve(uniq.size() * 2 + 16);
        for (size_t t = 0; t < uniq.size(); ++t) {
            ll k = uniq[t];
            ll s = 0;
            for (size_t u = 0; u < pv.size(); ++u) {
                if (xv[u] == 0) continue;
                ll p = pv[u];
                ll g = gcdll(p, k);
                ll A = k / g, B = p / g;
                // lcm = k*B
                if (B > n / k) continue;      // lcm > n -> T=0
                ll T = n / (k * B);
                ll term = xv[u] % MOD * (A % MOD) % MOD * (B % MOD) % MOD * S2(T) % MOD;
                s += term;
                if (s >= (ll)MOD * MOD) s %= MOD;
            }
            res[k] = s % MOD;
        }
        for (int i = 0; i < q; ++i) printf("%lld\n", res[ks[i]]);
    }
    return 0;
}
