#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) {
        vector<char> buf(M + 2, 0);
        scanf("%s", buf.data());
        g[i] = string(buf.data());
    }
    const int INF = 0x3f3f3f3f;
    vector<int> dis((size_t)N * M, INF);
    deque<int> dq;
    for (int c = 0; c < M; c++) {
        int id = (N - 1) * M + c;
        dis[id] = 0;
        dq.push_back(id);
    }
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        int r = u / M, c = u % M;
        int du = dis[u];
        // edge to the cell above: weight 0 if this cell is '#' else 1
        if (r > 0) {
            int w = (g[r][c] == '#') ? 0 : 1;
            int v = u - M;
            if (dis[v] > du + w) {
                dis[v] = du + w;
                if (w == 0) dq.push_front(v); else dq.push_back(v);
            }
        }
        // edge to the cell below: weight 0 iff the lower cell is '#'
        if (r + 1 < N && g[r + 1][c] == '#') {
            int v = u + M;
            if (dis[v] > du) {
                dis[v] = du;
                dq.push_front(v);
            }
        }
        if (g[r][c] == '#') {
            if (c > 0 && g[r][c - 1] == '#') {
                int v = u - 1;
                if (dis[v] > du) { dis[v] = du; dq.push_front(v); }
            }
            if (c + 1 < M && g[r][c + 1] == '#') {
                int v = u + 1;
                if (dis[v] > du) { dis[v] = du; dq.push_front(v); }
            }
        }
    }
    string out((size_t)N * (M + 1), '.');
    for (int i = 0; i < N; i++) out[(size_t)i * (M + 1) + M] = '\n';
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            if (g[r][c] == '#') {
                int d = dis[r * M + c];
                out[(size_t)(r + d) * (M + 1) + c] = '#';
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
