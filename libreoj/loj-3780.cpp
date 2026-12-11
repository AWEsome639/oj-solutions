#include <algorithm>
#include <cstdio>
#include <cstring>

const int DIM = 105;

int m, n;
int g[DIM][DIM];
int diff[DIM][DIM];
int cur[DIM][DIM];

bool feasible(int R, int C) {
    for (int i = 0; i <= m; ++i)
        for (int j = 0; j <= n; ++j) diff[i][j] = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            int v = diff[i][j];
            if (i > 0) v += cur[i - 1][j];
            if (j > 0) v += cur[i][j - 1];
            if (i > 0 && j > 0) v -= cur[i - 1][j - 1];
            int left = g[i][j] - v;
            if (left < 0) return false;
            if (left) {
                if (i + R > m || j + C > n) return false;
                diff[i][j] += left;
                diff[i + R][j] -= left;
                diff[i][j + C] -= left;
                diff[i + R][j + C] += left;
            }
            cur[i][j] = g[i][j];
        }
    }
    return true;
}

struct Cand {
    int area, r, c;
    bool operator<(const Cand &o) const { return area > o.area; }
};

int main() {
    scanf("%d %d", &m, &n);
    long long total = 0;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) {
            scanf("%d", &g[i][j]);
            total += g[i][j];
        }
    Cand cand[DIM * DIM];
    int cnt = 0;
    for (int r = 1; r <= m; ++r)
        for (int c = 1; c <= n; ++c) {
            cand[cnt].area = r * c;
            cand[cnt].r = r;
            cand[cnt].c = c;
            ++cnt;
        }
    std::sort(cand, cand + cnt);
    for (int i = 0; i < cnt; ++i) {
        if (total % cand[i].area != 0) continue;
        if (feasible(cand[i].r, cand[i].c)) {
            printf("%lld\n", total / cand[i].area);
            return 0;
        }
    }
    return 0;
}
