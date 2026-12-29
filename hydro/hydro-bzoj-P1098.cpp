#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        if (a < 1 || a > N || b < 1 || b > N || a == b) continue;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    set<int> unvis;
    for (int i = 1; i <= N; i++) unvis.insert(i);
    vector<int> mark(N + 1, 0);
    int stamp = 0;
    vector<int> sizes;
    while (!unvis.empty()) {
        int start = *unvis.begin();
        unvis.erase(unvis.begin());
        queue<int> q;
        q.push(start);
        int cnt = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            ++stamp;
            for (int v : adj[u]) mark[v] = stamp;
            for (auto it = unvis.begin(); it != unvis.end(); ) {
                int v = *it;
                if (mark[v] != stamp) {
                    q.push(v);
                    cnt++;
                    it = unvis.erase(it);
                } else {
                    ++it;
                }
            }
        }
        sizes.push_back(cnt);
    }
    sort(sizes.begin(), sizes.end());
    cout << sizes.size() << "\n";
    for (int s : sizes) cout << s << " ";
    cout << "\n";
    return 0;
}
