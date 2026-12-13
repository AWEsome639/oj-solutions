#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long pw(long long a, long long e) {
    a %= MOD;
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct Con { int x1,y1,x2,y2,v; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int h, w, m, n;
        cin >> h >> w >> m >> n;
        vector<Con> c(n);
        vector<int> xs, ys;
        for (int i = 0; i < n; ++i) {
            cin >> c[i].x1 >> c[i].y1 >> c[i].x2 >> c[i].y2 >> c[i].v;
            xs.push_back(c[i].x1); xs.push_back(c[i].x2 + 1);
            ys.push_back(c[i].y1); ys.push_back(c[i].y2 + 1);
        }
        xs.push_back(1); xs.push_back(h + 1);
        ys.push_back(1); ys.push_back(w + 1);
        sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        vector<int> rx, ry;
        for (int a = 0; a + 1 < (int)xs.size(); ++a) {
            if (xs[a] < xs[a+1]) rx.push_back(xs[a]);
        }
        for (int b = 0; b + 1 < (int)ys.size(); ++b) {
            if (ys[b] < ys[b+1]) ry.push_back(ys[b]);
        }
        struct Rect { long long area; int mask; };
        vector<Rect> rects;
        for (int a = 0; a + 1 < (int)xs.size(); ++a) {
            for (int b = 0; b + 1 < (int)ys.size(); ++b) {
                long long area = 1LL * (xs[a+1] - xs[a]) * (ys[b+1] - ys[b]);
                if (area <= 0) continue;
                int mask = 0;
                for (int i = 0; i < n; ++i) {
                    if (c[i].x1 <= xs[a] && xs[a+1] - 1 <= c[i].x2 &&
                        c[i].y1 <= ys[b] && ys[b+1] - 1 <= c[i].y2)
                        mask |= (1 << i);
                }
                rects.push_back({area, mask});
            }
        }
        long long ans = 0;
        int full = 1 << n;
        for (int s = 0; s < full; ++s) {
            long long prod = 1;
            for (const Rect &r : rects) {
                long long u;
                if (r.mask == 0) u = m;
                else {
                    u = LLONG_MAX;
                    for (int i = 0; i < n; ++i) {
                        if (r.mask >> i & 1) {
                            long long bnd = c[i].v - ((s >> i & 1) ? 1 : 0);
                            u = min(u, bnd);
                        }
                    }
                }
                if (u <= 0) { prod = 0; break; }
                prod = prod * pw(u, r.area) % MOD;
            }
            int pc=0; { int t=s; while(t){pc+=t&1;t>>=1;} } if (pc & 1) ans = (ans - prod + MOD) % MOD;
            else ans = (ans + prod) % MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}
// Time: O(2^n * n^2), Memory: O(n^2)
