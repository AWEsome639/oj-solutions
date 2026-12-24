#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int OFF = 100, SZ = 205;
static bool saved[SZ][SZ];
static inline ll cross(ll ax, ll ay, ll bx, ll by, ll px, ll py) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        memset(saved, 0, sizeof(saved));
        for (int i = 0; i < N; ++i) {
            char type;
            scanf(" %c", &type);
            if (type == 'C') {
                int x, y, r;
                scanf("%d %d %d", &x, &y, &r);
                int x0 = max(-OFF, x - r), x1 = min(SZ - 1 - OFF, x + r);
                int y0 = max(-OFF, y - r), y1 = min(SZ - 1 - OFF, y + r);
                for (int px = x0; px <= x1; ++px)
                    for (int py = y0; py <= y1; ++py) {
                        long long dx = px - x, dy = py - y;
                        if (dx * dx + dy * dy <= (long long)r * r) saved[px + OFF][py + OFF] = true;
                    }
            } else if (type == 'S') {
                int x, y, l;
                scanf("%d %d %d", &x, &y, &l);
                for (int px = x; px <= x + l; ++px)
                    for (int py = y; py <= y + l; ++py)
                        if (px >= -OFF && px < SZ - OFF && py >= -OFF && py < SZ - OFF) saved[px + OFF][py + OFF] = true;
            } else if (type == 'T') {
                ll x1, y1, x2, y2, x3, y3;
                scanf("%lld %lld %lld %lld %lld %lld", &x1, &y1, &x2, &y2, &x3, &y3);
                int minx = (int)min(x1, min(x2, x3)), maxx = (int)max(x1, max(x2, x3));
                int miny = (int)min(y1, min(y2, y3)), maxy = (int)max(y1, max(y2, y3));
                for (int px = minx; px <= maxx; ++px)
                    for (int py = miny; py <= maxy; ++py) {
                        ll c1 = cross(x1, y1, x2, y2, px, py);
                        ll c2 = cross(x2, y2, x3, y3, px, py);
                        ll c3 = cross(x3, y3, x1, y1, px, py);
                        bool inside = (c1 >= 0 && c2 >= 0 && c3 >= 0) || (c1 <= 0 && c2 <= 0 && c3 <= 0);
                        if (inside && px >= -OFF && px < SZ - OFF && py >= -OFF && py < SZ - OFF)
                            saved[px + OFF][py + OFF] = true;
                    }
            }
        }
        int cnt = 0;
        for (int i = 0; i < SZ; ++i)
            for (int j = 0; j < SZ; ++j) if (saved[i][j]) ++cnt;
        out += to_string(cnt);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
