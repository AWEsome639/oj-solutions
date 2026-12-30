#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        int n; scanf("%d", &n);
        char g[2][12];
        for (int r = 0; r < 2; r++) scanf("%s", g[r]);
        int N = 2 * n;
        int full = (1 << N) - 1;
        // color id per cell
        int col[16];
        for (int r = 0; r < 2; r++) for (int c = 0; c < n; c++) col[r * n + c] = g[r][c] - 'A';
        // rectangles: rowset {0},{1},{0,1} x col ranges
        vector<int> rmask, rcol;
        for (int ro = 0; ro < 2; ro++) {
            for (int mode = 0; mode < 2; mode++) {
                if (mode == 1 && ro != 0) continue;
                int r1 = (mode == 0) ? ro : 1;
                for (int c0 = 0; c0 < n; c0++) for (int c1 = c0; c1 < n; c1++) {
                    int m = 0;
                    for (int r = ro; r <= r1; r++) for (int c = c0; c <= c1; c++) m |= 1 << (r * n + c);
                    rmask.push_back(m);
                    rcol.push_back(-1);
                }
            }
        }
        static int dist[1 << 16];
        memset(dist, -1, sizeof(int) * (1 << N));
        queue<int> q; q.push(full); dist[full] = 0;
        while (!q.empty()) {
            int s = q.front(); q.pop();
            if (s == 0) break;
            for (size_t i = 0; i < rmask.size(); i++) {
                int R = rmask[i];
                int inter = s & R;
                if (!inter) continue;
                int c0 = -1; bool okc = true;
                for (int b = 0; b < N; b++) if (inter >> b & 1) {
                    if (c0 < 0) c0 = col[b]; else if (c0 != col[b]) { okc = false; break; }
                }
                if (!okc) continue;
                int ns = s & ~R;
                if (dist[ns] < 0) { dist[ns] = dist[s] + 1; q.push(ns); }
            }
        }
        printf("Case #%d: %d\n", tc, dist[0]);
    }
    return 0;
}
