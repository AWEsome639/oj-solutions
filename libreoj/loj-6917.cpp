#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, x, y;
    scanf("%d %d %d %d", &n, &m, &x, &y);
    vector<long long> d(x + 1);
    for (int i = 1; i <= x; i++) scanf("%lld", &d[i]);
    vector<int> sa(n + 1), sb(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d %d", &sa[i], &sb[i]);
    vector<vector<pair<int, long long>>> rule(x + 1);
    for (int i = 1; i <= m; i++) {
        int p, q; long long c;
        scanf("%d %d %lld", &p, &q, &c);
        rule[q].push_back(make_pair(p, c));
    }

    const long long NEG = -(1LL << 60);
    long long f = 0;
    vector<long long> g(y + 1, NEG);

    for (int i = 1; i <= n; i++) {
        int a = sa[i], b = sb[i];
        long long nf = f + d[b];
        for (size_t k = 0; k < rule[b].size(); k++) {
            int p = rule[b][k].first;
            long long c = rule[b][k].second;
            if (g[p] != NEG) nf = max(nf, g[p] + d[b] + c);
        }
        g[a] = max(g[a], f);
        f = nf;
    }
    printf("%lld\n", f);
    return 0;
}
// Time: O(n + m), Memory: O(x + y + m)
