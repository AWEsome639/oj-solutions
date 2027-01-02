#include <bits/stdc++.h>
using namespace std;

// ABC481 E - Most Brilliant Starry Sky
// Each star is a direction; a line through the origin splits the plane into two
// half planes whose directions form an open interval of width pi.
// No two stars are collinear with the origin, so no two directions differ by
// exactly pi -> the answer is the maximum number of directions inside a
// half-open angular window of width pi, found by a sliding window on the
// angularly sorted directions.

typedef long long ll;

struct Pt { ll x, y; };

static inline int halfOf(const Pt &a) {
    return (a.y > 0 || (a.y == 0 && a.x > 0)) ? 0 : 1;
}
static inline ll cross(const Pt &a, const Pt &b) {
    return a.x * b.y - a.y * b.x;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<Pt> v(n);
        for (int i = 0; i < n; i++) scanf("%lld %lld", &v[i].x, &v[i].y);
        sort(v.begin(), v.end(), [](const Pt &a, const Pt &b) {
            int ha = halfOf(a), hb = halfOf(b);
            if (ha != hb) return ha < hb;
            return cross(a, b) > 0;   // cross is never 0: distinct directions
        });
        int j = 0, ans = 0;
        for (int i = 0; i < n; i++) {
            if (j < i + 1) j = i + 1;
            // cross > 0 <=> the direction lies strictly inside (theta_i, theta_i + pi)
            while (j < i + n && cross(v[i], v[j % n]) > 0) j++;
            int cnt = j - i;          // includes star i itself
            if (cnt > ans) ans = cnt;
        }
        printf("%d\n", ans);
    }
    return 0;
}
