#include <bits/stdc++.h>
using namespace std;
int main() {
    int H, W;
    if (scanf("%d %d", &H, &W) != 2) return 0;
    vector<string> g(H);
    for (int i = 0; i < H; ++i) {
        static char buf[4005];
        scanf("%s", buf);
        g[i] = buf;
    }
    int N = H * W;
    vector<int> dist(N, -1);
    int start = -1;
    for (int i = 0; i < H && start < 0; ++i)
        for (int j = 0; j < W; ++j)
            if (g[i][j] != '.') { start = i * W + j; break; }
    if (start < 0) { printf("0\n"); return 0; }
    vector<int> cur, nxt, st, boundary;
    cur.reserve(1024); nxt.reserve(1024); st.reserve(1024); boundary.reserve(1024);
    dist[start] = 0;
    cur.push_back(start);
    int layer = 0, maxLayer = 0;
    while (!cur.empty()) {
        boundary.clear();
        st.assign(cur.begin(), cur.end());
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            int r = u / W, c = u - r * W;
            char ch = g[r][c];
            if (r > 0) {
                int v = u - W; char nc = g[r-1][c];
                if (nc != '.') { if (nc == ch) { if (dist[v] < 0) { dist[v] = layer; st.push_back(v); } } else if (dist[v] < 0) boundary.push_back(v); }
            }
            if (r + 1 < H) {
                int v = u + W; char nc = g[r+1][c];
                if (nc != '.') { if (nc == ch) { if (dist[v] < 0) { dist[v] = layer; st.push_back(v); } } else if (dist[v] < 0) boundary.push_back(v); }
            }
            if (c > 0) {
                int v = u - 1; char nc = g[r][c-1];
                if (nc != '.') { if (nc == ch) { if (dist[v] < 0) { dist[v] = layer; st.push_back(v); } } else if (dist[v] < 0) boundary.push_back(v); }
            }
            if (c + 1 < W) {
                int v = u + 1; char nc = g[r][c+1];
                if (nc != '.') { if (nc == ch) { if (dist[v] < 0) { dist[v] = layer; st.push_back(v); } } else if (dist[v] < 0) boundary.push_back(v); }
            }
        }
        nxt.clear();
        for (int v : boundary) {
            if (dist[v] < 0) { dist[v] = layer + 1; nxt.push_back(v); }
        }
        if (!nxt.empty()) maxLayer = layer + 1;
        cur.swap(nxt);
        ++layer;
    }
    printf("%d\n", maxLayer + 1);
    return 0;
}
