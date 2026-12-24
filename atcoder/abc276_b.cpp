#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> g(N + 1);
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    string out;
    for (int i = 1; i <= N; ++i) {
        sort(g[i].begin(), g[i].end());
        out += to_string(g[i].size());
        for (int v : g[i]) { out += ' '; out += to_string(v); }
        out += '\n';
    }
    cout << out;
    return 0;
}
