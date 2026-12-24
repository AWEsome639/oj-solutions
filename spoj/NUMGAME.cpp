#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static const int MAXA = 1000000;
static int loA[MAXA + 1], hiA[MAXA + 1];
static ll preLo[MAXA + 1], preHi[MAXA + 1];
static inline bool losingPair(ll a, ll b) {
    ll mx = max(a, b), mn = min(a, b);
    i128 d = (i128)2 * mx - mn;
    return d * d < (i128)5 * mn * mn;
}
int main() {
    long double phi = (1.0L + sqrtl(5.0L)) / 2.0L;
    for (int a = 1; a <= MAXA; ++a) {
        ll hi = (ll)floorl(phi * (long double)a);
        while (losingPair(a, hi + 1)) ++hi;
        while (hi > 0 && !losingPair(a, hi)) --hi;
        ll lo = (ll)floorl((long double)a / phi) + 1;
        while (lo > 1 && losingPair(a, lo - 1)) --lo;
        while (!losingPair(a, lo)) ++lo;
        hiA[a] = (int)hi; loA[a] = (int)lo;
        preHi[a] = preHi[a - 1] + hi;
        preLo[a] = preLo[a - 1] + lo;
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int A1, A2, B1, B2;
        scanf("%d %d %d %d", &A1, &A2, &B1, &B2);
        // first A with hiA[A] >= B1
        int L = (int)(lower_bound(hiA + 1, hiA + MAXA + 1, B1) - hiA);
        // last A with loA[A] <= B2
        int R = (int)(upper_bound(loA + 1, loA + MAXA + 1, B2) - loA) - 1;
        L = max(L, A1); R = min(R, A2);
        ll losing = 0;
        if (L <= R) {
            int p = (int)(upper_bound(loA + 1, loA + MAXA + 1, B1) - loA) - 1;
            int q = (int)(upper_bound(hiA + 1, hiA + MAXA + 1, B2) - hiA) - 1;
            vector<int> cuts;
            cuts.push_back(L); cuts.push_back(R + 1);
            if (p + 1 > L && p + 1 <= R) cuts.push_back(p + 1);
            if (q + 1 > L && q + 1 <= R) cuts.push_back(q + 1);
            sort(cuts.begin(), cuts.end());
            cuts.erase(unique(cuts.begin(), cuts.end()), cuts.end());
            for (size_t ci = 0; ci + 1 < cuts.size(); ++ci) {
                int s = cuts[ci], e = cuts[ci + 1]; // [s,e)
                ll len = e - s;
                ll sumUp = (e - 1 <= q) ? (preHi[e - 1] - preHi[s - 1]) : (ll)B2 * len;
                ll sumLow = (s > p) ? (preLo[e - 1] - preLo[s - 1]) : (ll)B1 * len;
                losing += sumUp - sumLow + len;
            }
        }
        ll total = (ll)(A2 - A1 + 1) * (B2 - B1 + 1);
        printf("Case #%d: %lld\n", tc, total - losing);
    }
    return 0;
}
