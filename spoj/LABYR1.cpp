#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    static vector<string> g;
    while (T--) {
        int C, R;
        scanf("%d %d", &C, &R);
        g.assign(R, string());
        char buf[1005];
        int start = -1;
        for (int i = 0; i < R; ++i) {
            scanf("%s", buf);
            g[i] = string(buf, C);
            if (start == -1) {
                size_t p = g[i].find('.');
                if (p != string::npos) start = i * C + (int)p;
            }
        }
        if (start == -1) { out += "Maximum rope length is 0.\n"; continue; }
        vector<int> dist(R * C, -1), q;
        q.reserve(R * C);
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        auto bfs = [&](int s) -> pair<int,int> {
            fill(dist.begin(), dist.end(), -1);
            q.clear();
            q.push_back(s);
            dist[s] = 0;
            int farNode = s, farDist = 0;
            for (size_t qi = 0; qi < q.size(); ++qi) {
                int v = q[qi];
                if (dist[v] > farDist) { farDist = dist[v]; farNode = v; }
                int r = v / C, c = v % C;
                for (int k = 0; k < 4; ++k) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                    if (g[nr][nc] != '.') continue;
                    int u = nr * C + nc;
                    if (dist[u] == -1) { dist[u] = dist[v] + 1; q.push_back(u); }
                }
            }
            return {farNode, farDist};
        };
        auto p1 = bfs(start);
        auto p2 = bfs(p1.first);
        out += "Maximum rope length is " + to_string(p2.second) + ".\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
