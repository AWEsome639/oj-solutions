#include <bits/stdc++.h>
using namespace std;

int m, n;
vector<vector<int>> bit;

void add(int x, int y, int v) {
    for (int i = x; i <= m; i += i & -i)
        for (int j = y; j <= n; j += j & -j)
            bit[i][j] += v;
}
int query(int x, int y) {
    int s = 0;
    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j)
            s += bit[i][j];
    return s;
}
int dirId(char c) {
    if (c == 'N') return 0;
    if (c == 'E') return 1;
    if (c == 'S') return 2;
    return 3; // W
}
char idDir(int d) {
    static const char mp[4] = {'N','E','S','W'};
    return mp[((d % 4) + 4) % 4];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> m >> n)) return 0;
    vector<string> grid(m + 1);
    for (int i = 1; i <= m; ++i) {
        cin >> grid[i];
        grid[i] = " " + grid[i];
    }
    bit.assign(m + 2, vector<int>(n + 2, 0));
    int c;
    cin >> c;
    while (c--) {
        char op;
        cin >> op;
        if (op == 'C') {
            int x1, y1, x2, y2, d;
            cin >> x1 >> y1 >> x2 >> y2 >> d;
            int v = (d == 0) ? 1 : 3;
            add(x1, y1, v);
            if (y2 + 1 <= n) add(x1, y2 + 1, -v);
            if (x2 + 1 <= m) add(x2 + 1, y1, -v);
            if (x2 + 1 <= m && y2 + 1 <= n) add(x2 + 1, y2 + 1, v);
        } else { // D
            int x, y;
            cin >> x >> y;
            int base = dirId(grid[x][y]);
            int delta = query(x, y);
            cout << idDir(base + delta) << '\n';
        }
    }
    return 0;
}
