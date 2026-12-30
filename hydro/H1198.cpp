#include <cstdio>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int K, N, M;
    scanf("%d %d %d", &K, &N, &M);
    vector<int> cow(K);
    for (int i = 0; i < K; ++i) scanf("%d", &cow[i]);
    vector<vector<int> > g(N + 1);
    for (int i = 0; i < M; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
    }
    vector<int> cnt(N + 1, 0);
    for (int k = 0; k < K; ++k) {
        vector<int> mark(N + 1, 0);
        queue<int> q;
        q.push(cow[k]);
        mark[cow[k]] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < g[u].size(); ++i) {
                int v = g[u][i];
                if (!mark[v]) { mark[v] = 1; q.push(v); }
            }
        }
        for (int v = 1; v <= N; ++v) if (mark[v]) ++cnt[v];
    }
    int ans = 0;
    for (int v = 1; v <= N; ++v) if (cnt[v] == K) ++ans;
    printf("%d\n", ans);
    return 0;
}
