#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    while (cin >> N && N != 0) {
        vector<pair<int,int>> pts(N);
        for (int i = 0; i < N; ++i) {
            cin >> pts[i].first >> pts[i].second;
        }
        map<int, vector<int>> byY, byX;
        for (int i = 0; i < N; ++i) {
            byY[pts[i].second].push_back(i);
            byX[pts[i].first].push_back(i);
        }
        for (auto &kv : byY) {
            sort(kv.second.begin(), kv.second.end(), [&](int a, int b) {
                return pts[a].first < pts[b].first;
            });
        }
        for (auto &kv : byX) {
            sort(kv.second.begin(), kv.second.end(), [&](int a, int b) {
                return pts[a].second < pts[b].second;
            });
        }
        vector<vector<int>> adj(N);
        for (auto &kv : byY) {
            auto &v = kv.second;
            for (size_t i = 0; i + 1 < v.size(); i += 2) {
                int a = v[i], b = v[i+1];
                adj[a].push_back(b);
                adj[b].push_back(a);
            }
        }
        for (auto &kv : byX) {
            auto &v = kv.second;
            for (size_t i = 0; i + 1 < v.size(); i += 2) {
                int a = v[i], b = v[i+1];
                adj[a].push_back(b);
                adj[b].push_back(a);
            }
        }
        // each vertex has exactly 2 neighbors
        vector<int> cycle;
        int start = 0;
        int first = adj[start][0];
        int prev = start;
        int cur = first;
        cycle.push_back(start);
        while (cur != start) {
            cycle.push_back(cur);
            int nxt = -1;
            for (int nb : adj[cur]) {
                if (nb != prev) {
                    nxt = nb;
                    break;
                }
            }
            prev = cur;
            cur = nxt;
        }
        // compute signed area2
        long long area2 = 0;
        for (int i = 0; i < N; ++i) {
            int j = (i + 1) % N;
            area2 += 1LL * pts[cycle[i]].first * pts[cycle[j]].second
                   - 1LL * pts[cycle[j]].first * pts[cycle[i]].second;
        }
        if (area2 > 0) {
            // counterclockwise, switch to other initial neighbor
            cycle.clear();
            first = adj[start][1];
            prev = start;
            cur = first;
            cycle.push_back(start);
            while (cur != start) {
                cycle.push_back(cur);
                int nxt = -1;
                for (int nb : adj[cur]) {
                    if (nb != prev) {
                        nxt = nb;
                        break;
                    }
                }
                prev = cur;
                cur = nxt;
            }
        }
        string ans;
        for (int i = 0; i < N; ++i) {
            int a = cycle[i];
            int b = cycle[(i + 1) % N];
            int dx = pts[b].first - pts[a].first;
            int dy = pts[b].second - pts[a].second;
            if (dx > 0) ans.push_back('E');
            else if (dx < 0) ans.push_back('W');
            else if (dy > 0) ans.push_back('N');
            else ans.push_back('S');
        }
        cout << ans << '\n';
    }
    return 0;
}
