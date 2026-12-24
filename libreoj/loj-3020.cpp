#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
int gcdint(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
ll modpow(ll a, ll e) {
    ll r = 1; a %= MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
struct Op { int a, b, k; ll x; };
int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    vector<Op> ops(m);
    int maxK = 0;
    for (int i = 0; i < m; ++i) {
        scanf("%d %d %lld %d", &ops[i].a, &ops[i].b, &ops[i].x, &ops[i].k);
        if (ops[i].k > maxK) maxK = ops[i].k;
    }
    vector<int> phi(maxK + 1);
    for (int i = 0; i <= maxK; ++i) phi[i] = i;
    if (maxK >= 1) phi[1] = 1;
    for (int i = 2; i <= maxK; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= maxK; j += i) phi[j] -= phi[j] / i;
        }
    }
    vector<int> S(maxK + 1, 0);
    for (int d = 1; d <= maxK; ++d) {
        ll term = (ll)d * d % MOD * (phi[d] % (int)MOD) % MOD;
        S[d] = (int)((S[d - 1] + term) % MOD);
    }
    vector<int>().swap(phi);
    vector<int> actG;
    vector<ll> actD;
    unordered_map<int, int> pos;
    pos.reserve((size_t)m * 2 + 10);
    string out;
    out.reserve((size_t)m * 12);
    for (int i = 0; i < m; ++i) {
        int a = ops[i].a, b = ops[i].b, k = ops[i].k;
        ll x = ops[i].x;
        int g = gcdint(a, b);
        ll denom = (ll)(a % MOD) * (b % MOD) % MOD;
        ll hnew = (x % MOD) * modpow(denom, MOD - 2) % MOD;
        ll D = (hnew - 1 + MOD) % MOD * ((ll)g * g % MOD) % MOD;
        auto it = pos.find(g);
        if (it == pos.end()) { pos[g] = (int)actG.size(); actG.push_back(g); actD.push_back(D); }
        else actD[it->second] = D;
        ll tri = (ll)k * (k + 1) / 2 % MOD;
        ll base = tri * tri % MOD;
        __int128 sum = 0;
        size_t cnt = actG.size();
        for (size_t j = 0; j < cnt; ++j) {
            int gg = actG[j];
            if (gg > k) continue;
            int t = k / gg;
            sum += (ll)actD[j] * S[t];
        }
        ll ans = (base + (ll)(sum % MOD)) % MOD;
        out += to_string(ans); out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
