#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll countUpTo(ll U, int D, int targetRem, int x) {
    if (U < 0) return 0;
    string s = to_string(U);
    int L = s.size();
    vector<int> nextRem(D * 10);
    for (int r = 0; r < D; ++r)
        for (int dig = 0; dig < 10; ++dig)
            nextRem[r * 10 + dig] = (int)(((ll)r * 10 + dig) % D);
    int S = 4 * D;
    vector<ll> cnt(S, 0), occ(S, 0), ncnt(S, 0), nocc(S, 0);
    auto idx = [D](int tight, int started, int rem) { return (tight * 2 + started) * D + rem; };
    cnt[idx(1, 0, 0)] = 1;
    for (int pos = 0; pos < L; ++pos) {
        fill(ncnt.begin(), ncnt.end(), 0);
        fill(nocc.begin(), nocc.end(), 0);
        int limD = s[pos] - '0';
        for (int tight = 0; tight <= 1; ++tight) {
            int lim = tight ? limD : 9;
            for (int started = 0; started <= 1; ++started) {
                int base = (tight * 2 + started) * D;
                for (int rem = 0; rem < D; ++rem) {
                    ll c = cnt[base + rem];
                    if (c == 0) continue;
                    ll o = occ[base + rem];
                    int baseRem = rem * 10;
                    for (int dig = 0; dig <= lim; ++dig) {
                        int nt = tight && (dig == limD);
                        int ns = started || (dig != 0);
                        int nr = nextRem[baseRem + dig];
                        int ni = (nt * 2 + ns) * D + nr;
                        ncnt[ni] += c;
                        nocc[ni] += o;
                        if (ns && dig == x) nocc[ni] += c;
                    }
                }
            }
        }
        cnt.swap(ncnt); occ.swap(nocc);
    }
    ll ans = 0;
    for (int tight = 0; tight <= 1; ++tight)
        for (int started = 0; started <= 1; ++started)
            ans += occ[(tight * 2 + started) * D + targetRem];
    return ans;
}
int main() {
    ll a, d, n;
    int x;
    while (scanf("%lld %lld %lld %d", &a, &d, &n, &x) == 4) {
        ll U = a + n * d;
        int D = (int)d;
        int targetRem = (int)(a % D);
        ll ans = countUpTo(U, D, targetRem, x) - countUpTo(a - 1, D, targetRem, x);
        printf("%lld\n", ans);
    }
    return 0;
}
