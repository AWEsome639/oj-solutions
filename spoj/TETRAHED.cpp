#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct P { ll x, y, z; };
static inline P sub(const P &a, const P &b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline ll orient(const P &a, const P &b, const P &c, const P &d) {
    P u = sub(b, a), v = sub(c, a), w = sub(d, a);
    return u.x * (v.y * w.z - v.z * w.y)
         - u.y * (v.x * w.z - v.z * w.x)
         + u.z * (v.x * w.y - v.y * w.x);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        P p[5];
        for (int i = 0; i < 5; ++i) scanf("%lld %lld %lld", &p[i].x, &p[i].y, &p[i].z);
        int ans = -1;
        for (int idx = 0; idx < 5 && ans == -1; ++idx) {
            P o[4]; int k = 0;
            for (int j = 0; j < 5; ++j) if (j != idx) o[k++] = p[j];
            const P &A = o[0], &B = o[1], &C = o[2], &D = o[3], &q = p[idx];
            ll vol = orient(A, B, C, D);
            if (vol == 0) continue;
            ll d1 = orient(q, B, C, D);
            ll d2 = orient(A, q, C, D);
            ll d3 = orient(A, B, q, D);
            ll d4 = orient(A, B, C, q);
            bool inside;
            if (vol > 0) inside = (d1 >= 0 && d2 >= 0 && d3 >= 0 && d4 >= 0);
            else inside = (d1 <= 0 && d2 <= 0 && d3 <= 0 && d4 <= 0);
            if (inside) ans = idx + 1;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
