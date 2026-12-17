#include <bits/stdc++.h>
using namespace std;

const int MAXN = 305;
int n;
int g[MAXN][MAXN];
int prefV[2 * MAXN][MAXN + 2];
int prefU[2 * MAXN + 2][MAXN + 2];

static inline int inside(int x, int y) { return x >= 1 && x <= n && y >= 1 && y <= n; }

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int y = 1; y <= n; y++) {
        char buf[MAXN];
        scanf("%s", buf);
        for (int x = 1; x <= n; x++) g[x][y] = (buf[x - 1] == '*');
    }
    // main diagonal v = x - y, prefix over x
    for (int v = -(n - 1); v <= n - 1; v++) {
        int *p = prefV[v + n];
        p[0] = 0;
        for (int x = 1; x <= n; x++) {
            int y = x - v;
            p[x] = p[x - 1] + (inside(x, y) && g[x][y]);
        }
    }
    // anti diagonal u = x + y, prefix over x
    for (int u = 2; u <= 2 * n; u++) {
        int *p = prefU[u];
        p[0] = 0;
        for (int x = 1; x <= n; x++) {
            int y = u - x;
            p[x] = p[x - 1] + (inside(x, y) && g[x][y]);
        }
    }
    long long ans = 0;
    // pairs sharing a main diagonal (v = x - y)
    for (int v = -(n - 1); v <= n - 1; v++) {
        vector<pair<int,int>> pts;
        for (int x = 1; x <= n; x++) {
            int y = x - v;
            if (inside(x, y) && g[x][y]) pts.push_back(make_pair(x, y));
        }
        int m = (int)pts.size();
        for (int i = 0; i < m; i++) {
            int x1 = pts[i].first, y1 = pts[i].second;
            int u1 = x1 + y1;
            for (int j = i + 1; j < m; j++) {
                int x2 = pts[j].first, y2 = pts[j].second;
                int d = 2 * (x2 - x1);
                int u2 = x2 + y2;
                for (int sgn = -1; sgn <= 1; sgn += 2) {
                    int v2 = v + sgn * d;
                    if (v2 < -(n - 1) || v2 > n - 1) continue;
                    int xlo = (u1 + v2) / 2, xhi = (u2 + v2) / 2;
                    if (xlo < 1) xlo = 1;
                    if (xhi > n) xhi = n;
                    if (xlo > xhi) continue;
                    ans += prefV[v2 + n][xhi] - prefV[v2 + n][xlo - 1];
                }
            }
        }
    }
    // pairs sharing an anti diagonal (u = x + y)
    for (int u = 2; u <= 2 * n; u++) {
        vector<pair<int,int>> pts;
        for (int x = 1; x <= n; x++) {
            int y = u - x;
            if (inside(x, y) && g[x][y]) pts.push_back(make_pair(x, y));
        }
        int m = (int)pts.size();
        for (int i = 0; i < m; i++) {
            int x1 = pts[i].first, y1 = pts[i].second;
            int v1 = x1 - y1;
            for (int j = i + 1; j < m; j++) {
                int x2 = pts[j].first, y2 = pts[j].second;
                int d = 2 * (x2 - x1);
                int v2 = x2 - y2;
                for (int sgn = -1; sgn <= 1; sgn += 2) {
                    int u2 = u + sgn * d;
                    if (u2 < 2 || u2 > 2 * n) continue;
                    int xlo = (u2 + v1) / 2, xhi = (u2 + v2) / 2;
                    if (xlo < 1) xlo = 1;
                    if (xhi > n) xhi = n;
                    if (xlo > xhi) continue;
                    ans += prefU[u2][xhi] - prefU[u2][xlo - 1];
                }
            }
        }
    }
    // corners were counted twice: subtract them once
    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= n; y++) {
            if (!g[x][y]) continue;
            for (int k = 1; x + k <= n || x - k >= 1; k++) {
                bool any = false;
                if (x + k <= n && y + k <= n && y - k >= 1) {
                    if (g[x + k][y + k] && g[x + k][y - k]) { ans--; any = true; }
                }
                if (x - k >= 1 && y + k <= n && y - k >= 1) {
                    if (g[x - k][y + k] && g[x - k][y - k]) { ans--; any = true; }
                }
                if (y + k <= n && x + k <= n && x - k >= 1) {
                    if (g[x + k][y + k] && g[x - k][y + k]) { ans--; any = true; }
                }
                if (y - k >= 1 && x + k <= n && x - k >= 1) {
                    if (g[x + k][y - k] && g[x - k][y - k]) { ans--; any = true; }
                }
                if (x + k > n && x - k < 1) break;
                if (!any && k > n) break;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
