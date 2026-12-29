#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int X, Y, M;
        cin >> X >> Y >> M;
        vector<ld> hx(M), hy(M);
        for (int i = 0; i < M; i++) { int a, b; cin >> a >> b; hx[i] = a; hy[i] = b; }
        auto dist2 = [&](ld x, ld y) -> ld {
            ld best = 1e100L;
            for (int i = 0; i < M; i++) {
                ld dx = x - hx[i], dy = y - hy[i];
                ld d = dx * dx + dy * dy;
                if (d < best) best = d;
            }
            return best;
        };
        ld bestX = 0, bestY = 0, bestD = -1;
        // include corners and grid starts
        const int G = 14;
        for (int gi = 0; gi < G; gi++) for (int gj = 0; gj < G; gj++) {
            ld cx = (ld)X * gi / (G - 1);
            ld cy = (ld)Y * gj / (G - 1);
            ld cur = dist2(cx, cy);
            ld step = max((ld)X, (ld)Y) * 0.5L;
            while (step > 1e-7L) {
                bool imp = false;
                for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) {
                    if (!dx && !dy) continue;
                    ld nx = cx + dx * step, ny = cy + dy * step;
                    if (nx < 0) nx = 0; if (nx > X) nx = X;
                    if (ny < 0) ny = 0; if (ny > Y) ny = Y;
                    ld d = dist2(nx, ny);
                    if (d > cur) { cur = d; cx = nx; cy = ny; imp = true; }
                }
                if (!imp) step *= 0.5L;
            }
            if (cur > bestD) { bestD = cur; bestX = cx; bestY = cy; }
        }
        auto rnd1 = [](ld v) -> ld { return floorl(v * 10.0L + 0.5L) / 10.0L; };
        ld px = rnd1(bestX), py = rnd1(bestY);
        cout << fixed << setprecision(1) << "The safest point is (" << px << ", " << py << ").\n";
    }
    return 0;
}
