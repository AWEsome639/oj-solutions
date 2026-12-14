#include <bits/stdc++.h>
using namespace std;

int main() {
    int W = 0, H = 0;
    if (scanf("%d %d", &W, &H) != 2) return 0;
    if (W <= 0 || H <= 0) return 0;
    const int total = W * H;

    vector<char> g(total, 0);
    int cnt = 0;
    int c;
    // Read every digit as one terrain value and skip all separators.
    // This still works when the width is greater than 40 and the given
    // lines do not match the map rows.
    while (cnt < total) {
        c = getchar();
        if (c == EOF) break;
        if (c >= '0' && c <= '9') g[cnt++] = (char)(c - '0');
    }
    if (cnt < total) return 0;

    vector<int> starts, knights;
    for (int i = 0; i < total; i++) {
        if (g[i] == 2) starts.push_back(i);
        else if (g[i] == 3) knights.push_back(i);
    }

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    // Multi-source BFS. With blockKnight set, cells holding 3 are walls,
    // because Bessie may not cross the knights' area before taking a bush.
    auto bfs = [&](const vector<int> &src, bool blockKnight) {
        vector<int> dist(total, -1);
        if (src.empty()) return dist;
        vector<int> q;
        q.reserve(total);
        for (size_t i = 0; i < src.size(); i++) {
            int s = src[i];
            if (g[s] == 1) continue;
            if (dist[s] == -1) {
                dist[s] = 0;
                q.push_back(s);
            }
        }
        size_t head = 0;
        while (head < q.size()) {
            int u = q[head++];
            int r = u / W;
            int cc = u - r * W;
            for (int t = 0; t < 4; t++) {
                int nr = r + dr[t];
                int nc = cc + dc[t];
                if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
                int v = nr * W + nc;
                if (dist[v] != -1) continue;
                if (g[v] == 1) continue;
                if (blockKnight && g[v] == 3) continue;
                dist[v] = dist[u] + 1;
                q.push_back(v);
            }
        }
        return dist;
    };

    vector<int> d1 = bfs(starts, true);    // from Bessie, 3 treated as wall
    vector<int> d2 = bfs(knights, false);  // from the knights' area

    int ans = -1;
    for (int i = 0; i < total; i++) {
        if (g[i] != 4) continue;
        if (d1[i] < 0 || d2[i] < 0) continue;
        int cur = d1[i] + d2[i];
        if (ans < 0 || cur < ans) ans = cur;
    }
    printf("%d\n", ans < 0 ? 0 : ans);
    return 0;
}
