#include <bits/stdc++.h>
using namespace std;
int main() {
    int R, C;
    while (scanf("%d %d", &R, &C) == 2) {
        vector<string> g(R);
        for (int i = 0; i < R; ++i) {
            char buf[32];
            scanf("%s", buf);
            g[i] = buf;
        }
        vector<string> h = g;
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if (g[r][c] != 'X') continue;
                int sea = 0;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C || g[nr][nc] == '.') ++sea;
                }
                if (sea >= 3) h[r][c] = '.';
            }
        int minR = R, maxR = -1, minC = C, maxC = -1;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                if (h[r][c] == 'X') {
                    minR = min(minR, r); maxR = max(maxR, r);
                    minC = min(minC, c); maxC = max(maxC, c);
                }
        for (int r = minR; r <= maxR; ++r) {
            for (int c = minC; c <= maxC; ++c) putchar(h[r][c]);
            putchar('\n');
        }
    }
    return 0;
}
