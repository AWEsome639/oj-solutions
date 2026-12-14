#include <bits/stdc++.h>
using namespace std;
// LOJ 6093 「Codeforces Round #418」白金夜话  (CF 814D)
//
// Circles are pairwise disjoint or tangent, so containment gives a forest; each
// circle's parent is the smallest circle strictly containing it.  Splitting the
// plane into annuli (circle minus its children) makes the xor area of a set the
// sum over its circles of annulus*[odd number of set-circles covering it], and
// the optimal 2-colouring collapses to the classic depth rule:
//     answer = pi * sum over circles of r^2 * sgn(depth),
//     sgn = +1 for depth 0 and for odd depth, -1 for positive even depth.
// Pair containment is tested exactly in integers: because of the guarantee two
// circles either have dist >= r1+r2 or dist <= |r1-r2|, the single test
//   dist^2 < (r1+r2)^2
// is equivalent to containment (tangency included), so no epsilons are needed.
struct Circle { long long x, y, r; };
static bool cmpR(const Circle &a, const Circle &b) { return a.r > b.r; }
static vector<Circle> c;
static vector<vector<int> > ch;
static long long dfs(int u, int depth) {
    long long res = 0;
    for (size_t i = 0; i < ch[u].size(); i++) res += dfs(ch[u][i], depth + 1);
    long long r = c[u].r;
    res += r * r * (((depth == 0 || (depth & 1)) ? 1 : -1));
    return res;
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    c.resize(n);
    for (int i = 0; i < n; i++) {
        if (scanf("%lld %lld %lld", &c[i].x, &c[i].y, &c[i].r) != 3) return 0;
    }
    sort(c.begin(), c.end(), cmpR);
    ch.assign(n, vector<int>());
    vector<char> covered(n, 0);
    vector<int> roots;
    // i runs over circles of increasing radius, j over the not-yet-parented
    // smaller ones: the first i that contains j is j's smallest container.
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            if (covered[j]) continue;
            long long dx = c[i].x - c[j].x, dy = c[i].y - c[j].y;
            long long sum = c[i].r + c[j].r;
            if (dx * dx + dy * dy < sum * sum) { ch[i].push_back(j); covered[j] = 1; }
        }
    }
    for (int i = 0; i < n; i++) if (!covered[i]) roots.push_back(i);
    long long ans = 0;
    for (size_t i = 0; i < roots.size(); i++) ans += dfs(roots[i], 0);
    const double PI = acos(-1.0);
    printf("%.8f\n", (double)ans * PI);
    return 0;
}
