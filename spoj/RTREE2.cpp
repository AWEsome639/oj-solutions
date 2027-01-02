#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int N;
long long K;
vector<long long> a;
vector<vector<int>> g;
long long bad = 0;

void dfs(int u, int p, long long mx, long long mn) {
    for (int v : g[u]) {
        if (v == p) continue;
        long long nmx = max(mx, a[v]);
        long long nmn = min(mn, a[v]);
        if (nmx - nmn < K) bad++;
        dfs(v, u, nmx, nmn);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> K;
    a.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) cin >> a[i];
    g.assign(N + 1, vector<int>());
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int s = 1; s <= N; s++) {
        dfs(s, -1, a[s], a[s]);
    }
    bad /= 2;
    long long total = 1LL * N * (N - 1) / 2;
    cout << total - bad << "\n";
    return 0;
}
