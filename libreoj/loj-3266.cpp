#include <bits/stdc++.h>
using namespace std;

const int MAXN = 305;
int n;
char g[MAXN][MAXN];

int inside(int x, int y) { return x >= 1 && x <= n && y >= 1 && y <= n; }

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%s", g[i] + 1);
    long long ans = 0;

    // pairs sharing a row
    for (int y = 1; y <= n; y++) {
        for (int x1 = 1; x1 <= n; x1++) {
            if (g[y][x1] != '*') continue;
            for (int x2 = x1 + 1; x2 <= n; x2++) {
                if (g[y][x2] != '*') continue;
                int d = x2 - x1;
                if (d & 1) continue;
                int xm = (x1 + x2) / 2, half = d / 2;
                if (inside(xm, y - half) && g[y - half][xm] == '*') ans++;
                if (inside(xm, y + half) && g[y + half][xm] == '*') ans++;
            }
        }
    }
    // pairs sharing a column
    for (int x = 1; x <= n; x++) {
        for (int y1 = 1; y1 <= n; y1++) {
            if (g[y1][x] != '*') continue;
            for (int y2 = y1 + 1; y2 <= n; y2++) {
                if (g[y2][x] != '*') continue;
                int d = y2 - y1;
                if (d & 1) continue;
                int ym = (y1 + y2) / 2, half = d / 2;
                if (inside(x - half, ym) && g[ym][x - half] == '*') ans++;
                if (inside(x + half, ym) && g[ym][x + half] == '*') ans++;
            }
        }
    }
    // main diagonal x - y = c
    for (int c = -(n - 1); c <= n - 1; c++) {
        vector<int> xs;
        for (int x = 1; x <= n; x++) {
            int y = x - c;
            if (inside(x, y) && g[y][x] == '*') xs.push_back(x);
        }
        for (size_t i = 0; i < xs.size(); i++) {
            for (size_t j = i + 1; j < xs.size(); j++) {
                int x1 = xs[i], x2 = xs[j];
                if ((x1 + x2) & 1) continue;
                int h = x2 - x1;
                int xm = (x1 + x2) / 2, ym = xm - c;
                if (inside(xm - h, ym + h) && g[ym + h][xm - h] == '*') ans++;
                if (inside(xm + h, ym - h) && g[ym - h][xm + h] == '*') ans++;
            }
        }
    }
    // anti diagonal x + y = s
    for (int s = 2; s <= 2 * n; s++) {
        vector<int> xs;
        for (int x = 1; x <= n; x++) {
            int y = s - x;
            if (inside(x, y) && g[y][x] == '*') xs.push_back(x);
        }
        for (size_t i = 0; i < xs.size(); i++) {
            for (size_t j = i + 1; j < xs.size(); j++) {
                int x1 = xs[i], x2 = xs[j];
                if ((x1 + x2) & 1) continue;
                int h = x2 - x1;
                int xm = (x1 + x2) / 2, ym = s - xm;
                if (inside(xm - h, ym - h) && g[ym - h][xm - h] == '*') ans++;
                if (inside(xm + h, ym + h) && g[ym + h][xm + h] == '*') ans++;
            }
        }
    }

    printf("%lld\n", ans);
    return 0;
}
// Time: O(n^3), Memory: O(n^2)
