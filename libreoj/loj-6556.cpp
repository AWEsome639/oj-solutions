#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

/* A trinity is a right isosceles triangle of cells whose legs follow rows
   and columns (4 orientations). With f[i][j] = largest uniform such
   triangle anchored at (i,j) going right and down, f[i][j] = 1 +
   min(f[i+1][j], f[i][j+1]) whenever the colours agree, and every size
   >= 2 counts once. Rotate the grid 4 times and sum the answers. */
static long long countOne(const vector<string> &g, int n, int m) {
    vector<vector<int> > f(n + 1, vector<int>(m + 1, 0));
    long long total = 0;
    for (int i = n - 1; i >= 0; --i) {
        for (int j = m - 1; j >= 0; --j) {
            int a = 0, b = 0;
            if (i + 1 < n && g[i + 1][j] == g[i][j]) a = f[i + 1][j];
            if (j + 1 < m && g[i][j + 1] == g[i][j]) b = f[i][j + 1];
            int v = 1 + (a < b ? a : b);
            f[i][j] = v;
            if (v >= 2) total += v - 1;
        }
    }
    return total;
}

static vector<string> rotate90(const vector<string> &g, int n, int m) {
    vector<string> r(m, string(n, ' '));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) r[j][n - 1 - i] = g[i][j];
    return r;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<string> g(n);
    char buf[1005];
    for (int i = 0; i < n; ++i) {
        scanf("%s", buf);
        g[i] = string(buf);
    }
    long long ans = 0;
    int cn = n, cm = m;
    for (int step = 0; step < 4; ++step) {
        ans += countOne(g, cn, cm);
        vector<string> t = rotate90(g, cn, cm);
        swap(g, t);
        swap(cn, cm);
    }
    printf("%lld\n", ans);
    return 0;
}
