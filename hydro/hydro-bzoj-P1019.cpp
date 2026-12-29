#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    int prio[3][3];
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) prio[i][j] = 100;
    for (int t = 0; t < 6; t++) {
        string mv;
        cin >> mv;
        if ((int)mv.size() < 2) continue;
        int a = mv[0] - 'A', b = mv[1] - 'A';
        if (a >= 0 && a < 3 && b >= 0 && b < 3) prio[a][b] = t;
    }
    vector<array<int,3>> g(n + 1);
    vector<array<ll,3>> f(n + 1);
    for (int j = 0; j < 3; j++) {
        int a1 = (j + 1) % 3, a2 = (j + 2) % 3;
        if (prio[j][a1] < prio[j][a2]) g[1][j] = a1;
        else g[1][j] = a2;
        f[1][j] = 1;
    }
    for (int i = 2; i <= n; i++) {
        for (int x = 0; x < 3; x++) {
            int y = g[i - 1][x];
            int z = 3 - x - y;
            if (g[i - 1][y] == z) {
                g[i][x] = z;
                f[i][x] = f[i - 1][x] + 1 + f[i - 1][y];
            } else {
                g[i][x] = y;
                f[i][x] = 2 * f[i - 1][x] + f[i - 1][y] + 2;
            }
        }
    }
    cout << f[n][0] << "\n";
    return 0;
}
