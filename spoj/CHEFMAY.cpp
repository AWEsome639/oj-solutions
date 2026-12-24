#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        long long cnt[4][2][2] = {};
        for (int i = 0; i < n; ++i) {
            int x, y;
            scanf("%d %d", &x, &y);
            int q = -1;
            if (x > 0 && y > 0) q = 0;
            else if (x > 0 && y < 0) q = 1;
            else if (x < 0 && y < 0) q = 2;
            else if (x < 0 && y > 0) q = 3;
            if (q == -1) continue;
            int px = ((x % 2) + 2) % 2;
            int py = ((y % 2) + 2) % 2;
            cnt[q][px][py]++;
        }
        long long ans = 0;
        for (int ax = 0; ax < 2; ++ax) for (int ay = 0; ay < 2; ++ay)
        for (int bx = 0; bx < 2; ++bx) for (int by = 0; by < 2; ++by)
        for (int cx = 0; cx < 2; ++cx) for (int cy = 0; cy < 2; ++cy)
        for (int dx = 0; dx < 2; ++dx) for (int dy = 0; dy < 2; ++dy) {
            long long ways = cnt[0][ax][ay] * cnt[1][bx][by];
            ways = ways * cnt[2][cx][cy];
            ways = ways * cnt[3][dx][dy];
            if (ways == 0) continue;
            int s = (ax * by + ay * bx + bx * cy + by * cx + cx * dy + cy * dx + dx * ay + dy * ax) & 1;
            if (s == 0) ans += ways;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
