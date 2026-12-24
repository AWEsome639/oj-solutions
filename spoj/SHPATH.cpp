#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int S;
    if (!(cin >> S)) return 0;
    string out;
    while (S--) {
        int n;
        cin >> n;
        vector<vector<pair<int,int>>> adj(n);
        unordered_map<string,int> id;
        id.reserve(n * 2);
        for (int i = 0; i < n; ++i) {
            string name;
            cin >> name;
            id[name] = i;
            int p;
            cin >> p;
            adj[i].reserve(p);
            for (int j = 0; j < p; ++j) {
                int nr, cost;
                cin >> nr >> cost;
                --nr;
                adj[i].push_back({nr, cost});
            }
        }
        int r;
        cin >> r;
        const int INF = 1e9;
        while (r--) {
            string a, b;
            cin >> a >> b;
            int s = id[a], target = id[b];
            vector<int> dist(n, INF);
            priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
            dist[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto pr = pq.top(); pq.pop();
                int d = pr.first, u = pr.second;
                if (d != dist[u]) continue;
                if (u == target) break;
                for (auto &e : adj[u]) {
                    int v = e.first, w = e.second;
                    if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
                }
            }
            out += to_string(dist[target]);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
