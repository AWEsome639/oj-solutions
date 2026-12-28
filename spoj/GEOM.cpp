#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using i128 = __int128_t;
struct Line { i64 A, B, C; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 ox, oy, s, px, py;
    if (!(cin >> ox >> oy >> s >> px >> py)) return 0;
    // Doubled coordinates keep all square vertices integral.
    i64 ax = 2*ox + s, ay = 2*oy + s;
    i64 bx = 2*ox + s, by = 2*oy - s;
    i64 cx = 2*ox - s, cy = 2*oy - s;
    i64 dx = 2*ox - s, dy = 2*oy + s;
    i64 qx = 2*px, qy = 2*py;
    auto make_perp = [&](i64 vx, i64 vy, i64 wx, i64 wy) -> Line {
        // line through V perpendicular to WQ: normal vector = Q-W
        i64 A = qx - wx, B = qy - wy;
        i64 C = -(A*vx + B*vy);
        return {A, B, C};
    };
    // a through A perp BP, b through B perp CP, c through C perp DP, d through D perp AP
    Line ls[4] = {
        make_perp(ax, ay, bx, by),
        make_perp(bx, by, cx, cy),
        make_perp(cx, cy, dx, dy),
        make_perp(dx, dy, ax, ay)
    };
    int i1 = -1, i2 = -1;
    for (int i = 0; i < 4 && i1 < 0; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            i128 det = (i128)ls[i].A * ls[j].B - (i128)ls[j].A * ls[i].B;
            if (det != 0) { i1 = i; i2 = j; break; }
        }
    }
    if (i1 < 0) { cout << "YES\n0.0 0.0\n"; return 0; }
    const Line &p = ls[i1], &q = ls[i2];
    i128 det = (i128)p.A * q.B - (i128)q.A * p.B;
    i128 xnum = (i128)p.B * q.C - (i128)q.B * p.C;
    i128 ynum = (i128)p.C * q.A - (i128)q.C * p.A;
    for (int k = 0; k < 4; ++k) {
        i128 val = (i128)ls[k].A * xnum + (i128)ls[k].B * ynum + (i128)ls[k].C * det;
        if (val != 0) { cout << "NO\n"; return 0; }
    }
    long double x = (long double)xnum / (long double)det / 2.0L;
    long double y = (long double)ynum / (long double)det / 2.0L;
    cout << "YES\n" << fixed << setprecision(1) << (double)x << ' ' << (double)y << '\n';
    return 0;
}
