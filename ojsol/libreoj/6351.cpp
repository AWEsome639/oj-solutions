#include <bits/stdc++.h>
using namespace std;
using int6 = long long;

int6 solve(int6 n, int6 h, int6 x, int6 y, int6 a, int6 b) {
    bool goalStart = (x == 1 || x == n) && (y == 1 || y == h);
    if (goalStart) return 0;

    bool canUp = (y <= h - b);
    bool canDn = (y > b);

    const int6 INF = LLONG_MAX;
    int6 best = INF;

    int6 Xs[2] = {1, n};
    int6 Ys[2] = {1, h};
    for (int6 X : Xs) {
        for (int6 Y : Ys) {
            if ((Y - y) % b != 0) continue;
            if ((X - x) % a != 0) continue;
            int6 c = (Y - y) / b;
            int6 e = (X - x) / a;
            if (c > 0 && !canUp) continue;
            if (c < 0 && !canDn) continue;
            if ((c & 1LL) != (e & 1LL)) continue;
            int6 t = max(llabs(c), llabs(e));
            if ((t & 1LL) != (c & 1LL)) t++;
            best = min(best, t);
        }
    }
    return best == INF ? -1 : best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int6 n, h, x, y, a, b;
        cin >> n >> h >> x >> y >> a >> b;
        cout << solve(n, h, x, y, a, b) << '\n';
    }
    return 0;
}
