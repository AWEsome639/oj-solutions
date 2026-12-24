#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
static const ll P = 304250263527210LL;
static const int M = 30030; // 2*3*5*7*11*13
static const ll PHI6 = 5760;
static int pref[30031];
static vector<pair<ll,int>> subs;
static void genSubs(const int *pr, int idx, int cnt, ll prod, int sign) {
    if (idx == 7) { subs.push_back({prod, sign}); return; }
    genSubs(pr, idx + 1, cnt, prod, sign);
    genSubs(pr, idx + 1, cnt + 1, prod * pr[idx], -sign);
}
static inline ll coprime6(ull X) {
    return (ll)(X / M) * PHI6 + pref[(int)(X % M)];
}
static inline ll coprimeAll(ull X) {
    ll res = 0;
    for (auto &pr : subs) {
        ll c = pr.first;
        if ((ull)c > X) continue;
        res += pr.second * coprime6(X / (ull)c);
    }
    return res;
}
static inline ull countMangu(ull X) {
    return X - (ull)coprimeAll(X);
}
static ll modpow(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    while (e > 0) { if (e & 1) r = (ll)((i128)r * a % mod); a = (ll)((i128)a * a % mod); e >>= 1; }
    return r;
}
int main() {
    pref[0] = 0;
    for (int i = 1; i < M; ++i) pref[i] = pref[i - 1] + ((i % 2 != 0 && i % 3 != 0 && i % 5 != 0 && i % 7 != 0 && i % 11 != 0 && i % 13 != 0) ? 1 : 0);
    pref[M] = pref[M - 1];
    int remPr[7] = {17, 19, 23, 29, 31, 37, 41};
    genSubs(remPr, 0, 0, 1, 1);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ull k;
        scanf("%llu", &k);
        ull lo = 1, hi = (ull)P;
        while (lo < hi) {
            ull mid = lo + (hi - lo) / 2;
            if (countMangu(mid) >= k) hi = mid;
            else lo = mid + 1;
        }
        out += to_string(lo);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
