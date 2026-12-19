#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    int m;
    if (scanf("%lld %d", &n, &m) != 2) return 0;
    vector<pair<int, long long> > v;
    v.reserve(m);
    for (int i = 0; i < m; ++i) {
        int p;
        long long a;
        scanf("%d %lld", &p, &a);
        if (a > 0) v.push_back(make_pair(p, a));
    }
    // buy from the cheapest farmer first; pair sorts by price, then amount
    sort(v.begin(), v.end());
    long long need = n, cost = 0;
    for (size_t i = 0; i < v.size() && need > 0; ++i) {
        long long take = min(need, v[i].second);
        cost += take * (long long)v[i].first;
        need -= take;
    }
    printf("%lld\n", cost);
    return 0;
}
