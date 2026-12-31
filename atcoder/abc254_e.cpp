#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M; scanf("%d %d", &N, &M);
    vector<vector<int>> g(N);
    for (int i = 0; i < M; i++) { int a, b; scanf("%d %d", &a, &b); --a; --b; g[a].push_back(b); g[b].push_back(a); }
    int Q; scanf("%d", &Q);
    vector<int> seen(N, 0); int stamp = 0;
    while (Q--) {
        int x, k; scanf("%d %d", &x, &k); --x;
        ++stamp;
        vector<int> cur = {x}; seen[x] = stamp; long long sum = 0;
        sum += x + 1;
        for (int d = 0; d < k; d++) {
            vector<int> nxt;
            for (int v : cur) for (int u : g[v]) if (seen[u] != stamp) { seen[u] = stamp; nxt.push_back(u); sum += u + 1; }
            cur.swap(nxt);
        }
        printf("%lld\n", sum);
    }
    return 0;
}
