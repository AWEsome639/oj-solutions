#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

struct Cell {
    int color, row, col;
};
static bool byColor(const Cell &a, const Cell &b) {
    if (a.color != b.color) return a.color < b.color;
    if (a.row != b.row) return a.row < b.row;
    return a.col < b.col;
}

Cell cells[500005];
int cols[500005];

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    int tot = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            int c;
            scanf("%d", &c);
            cells[tot].color = c;
            cells[tot].row = i;
            cells[tot].col = j;
            ++tot;
        }
    sort(cells, cells + tot, byColor);
    long long ans = 0;
    for (int i = 0; i < tot; ) {
        int j = i;
        while (j < tot && cells[j].color == cells[i].color) ++j;
        int k = j - i;
        for (int t = 0; t < k; ++t)
            ans += (long long)cells[i + t].row * (2LL * t - k + 1);
        for (int t = 0; t < k; ++t) cols[t] = cells[i + t].col;
        sort(cols, cols + k);
        for (int t = 0; t < k; ++t)
            ans += (long long)cols[t] * (2LL * t - k + 1);
        i = j;
    }
    printf("%lld\n", ans);
    return 0;
}
