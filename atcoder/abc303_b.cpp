#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<char>> adj(N + 1, vector<char>(N + 1, 0));
    for (int i = 0; i < M; ++i) {
        vector<int> a(N);
        for (int j = 0; j < N; ++j) cin >> a[j];
        for (int j = 0; j + 1 < N; ++j) { adj[a[j]][a[j + 1]] = 1; adj[a[j + 1]][a[j]] = 1; }
    }
    int ans = 0;
    for (int x = 1; x <= N; ++x) for (int y = x + 1; y <= N; ++y) if (!adj[x][y]) ++ans;
    cout << ans << "\n";
    return 0;
}
