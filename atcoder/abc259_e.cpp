#include <bits/stdc++.h>
using namespace std;
typedef long long i64;

// Count distinct LCM values after replacing exactly one a_i with 1.
// For each prime p let mx1 >= mx2 be the two largest exponents and cnt1 the number
// of indices attaining mx1.  Replacing i changes the LCM only for primes where i is
// the unique index with exponent mx1; the resulting LCM equals total_lcm / Q_i with
// Q_i = prod p^(mx1-mx2).  Distinct Q_i <-> distinct results, so count distinct
// signatures (multisets of (p, mx1-mx2)).

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<vector<pair<i64, i64> > > fac(N);
    vector<pair<i64, int> > items;       // (p, exponent) flattened with index
    for (int i = 0; i < N; i++) {
        int m;
        scanf("%d", &m);
        fac[i].resize(m);
        for (int j = 0; j < m; j++) {
            i64 p, e;
            scanf("%lld %lld", &p, &e);
            fac[i][j] = make_pair(p, e);
            items.push_back(make_pair(p, i));
        }
    }
    // gather per-prime statistics
    unordered_map<i64, i64> mx1, mx2;
    unordered_map<i64, int> cnt1;
    // we need exponents: easiest re-walk fac
    for (int i = 0; i < N; i++)
        for (size_t j = 0; j < fac[i].size(); j++) {
            i64 p = fac[i][j].first, e = fac[i][j].second;
            auto it = mx1.find(p);
            if (it == mx1.end()) {
                mx1[p] = e; mx2[p] = 0; cnt1[p] = 1;
            } else if (e > it->second) {
                mx2[p] = it->second; it->second = e; cnt1[p] = 1;
            } else if (e == it->second) {
                cnt1[p] += 1;
                if (e > mx2[p]) mx2[p] = e;
            } else if (e > mx2[p]) {
                mx2[p] = e;
            }
        }
    vector<vector<pair<i64, i64> > > sig(N);
    for (int i = 0; i < N; i++)
        for (size_t j = 0; j < fac[i].size(); j++) {
            i64 p = fac[i][j].first, e = fac[i][j].second;
            if (e == mx1[p] && cnt1[p] == 1) sig[i].push_back(make_pair(p, e - mx2[p]));
        }
    sort(sig.begin(), sig.end());
    long long ans = 0;
    for (int i = 0; i < N; i++)
        if (i == 0 || !(sig[i] == sig[i - 1])) ans++;
    printf("%lld\n", ans);
    return 0;
}
