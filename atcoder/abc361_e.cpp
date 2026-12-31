#include <bits/stdc++.h>
using namespace std;
int main() {
    int N; scanf("%d", &N);
    vector<vector<pair<int,long long>>> g(N);
    long long sum = 0;
    for (int i = 0; i < N - 1; i++) { int a, b; long long c; scanf("%d %d %lld", &a, &b, &c); --a; --b; g[a].push_back({b, c}); g[b].push_back({a, c}); sum += c; }
    auto far = [&](int s) {
        vector<long long> d(N, -1); d[s] = 0;
        vector<int> st = {s};
        while (!st.empty()) { int v = st.back(); st.pop_back(); for (auto [u, w] : g[v]) if (d[u] < 0) { d[u] = d[v] + w; st.push_back(u); } }
        int bv = 0; for (int i = 0; i < N; i++) if (d[i] > d[bv]) bv = i;
        return make_pair(bv, d[bv]);
    };
    int u = far(0).first;
    long long dia = far(u).second;
    printf("%lld\n", 2 * sum - dia);
    return 0;
}
