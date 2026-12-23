#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; ++i) {
        char buf[64];
        scanf("%s", buf);
        g[i] = buf;
    }
    vector<vector<int>> h(N, vector<int>(N));
    vector<int> vals;
    vals.reserve(N * N);
    int sr = -1, sc = -1;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c) {
            scanf("%d", &h[r][c]);
            vals.push_back(h[r][c]);
            if (g[r][c] == 'S') { sr = r; sc = c; }
        }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int totalF = 0;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c) if (g[r][c] == 'F') ++totalF;
    vector<int> seen(N * N, 0);
    int stamp = 0;
    auto connected = [&](int lo, int hi) -> bool {
        if (h[sr][sc] < lo || h[sr][sc] > hi) return false;
        ++stamp;
        vector<int> q;
        q.reserve(N * N);
        int s = sr * N + sc;
        seen[s] = stamp;
        q.push_back(s);
        int gotF = (g[sr][sc] == 'F') ? 1 : 0;
        for (size_t head = 0; head < q.size(); ++head) {
            int id = q[head];
            int r = id / N, c = id % N;
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
                    int nid = nr * N + nc;
                    if (seen[nid] == stamp) continue;
                    if (h[nr][nc] < lo || h[nr][nc] > hi) continue;
                    seen[nid] = stamp;
                    if (g[nr][nc] == 'F') ++gotF;
                    q.push_back(nid);
                }
        }
        return gotF == totalF;
    };
    int U = (int)vals.size();
    int ans = INT_MAX;
    int r = 0;
    for (int l = 0; l < U; ++l) {
        if (r < l) r = l;
        while (r < U && !connected(vals[l], vals[r])) ++r;
        if (r == U) break;
        ans = min(ans, vals[r] - vals[l]);
    }
    printf("%d\n", ans);
    return 0;
}
