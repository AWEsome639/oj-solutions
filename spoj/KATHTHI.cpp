#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int R, C;
        scanf("%d %d", &R, &C);
        vector<string> g(R);
        char buf[1005];
        for (int i = 0; i < R; ++i) {
            scanf("%s", buf);
            g[i] = buf;
        }
        int V = R * C;
        const int INF = 1e9;
        vector<int> dist(V, INF);
        deque<int> dq;
        dist[0] = 0;
        dq.push_back(0);
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        while (!dq.empty()) {
            int u = dq.front(); dq.pop_front();
            int r = u / C, c = u % C;
            int du = dist[u];
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                int v = nr * C + nc;
                int w = (g[r][c] != g[nr][nc]) ? 1 : 0;
                if (du + w < dist[v]) {
                    dist[v] = du + w;
                    if (w == 0) dq.push_front(v);
                    else dq.push_back(v);
                }
            }
        }
        out += to_string(dist[V - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
