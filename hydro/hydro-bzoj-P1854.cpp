#include <bits/stdc++.h>
using namespace std;

// Equipment as edge between its two attribute values.
// A connected component with v vertices and e edges can match min(v, e) vertices:
//   e >= v (has cycle/surplus edge): all v matchable;
//   tree (e = v-1): exactly one vertex (any) left unmatched.
// So answer = min over tree components of (max vertex in component) - 1.
const int MAXV = 10000;
int fa[MAXV + 1], mxv[MAXV + 1], cyc[MAXV + 1];

int find(int x) {
    while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; }
    return x;
}

int main() {
    for (int i = 1; i <= MAXV; ++i) { fa[i] = i; mxv[i] = i; cyc[i] = 0; }
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        int a, b;
        scanf("%d%d", &a, &b);
        if (a < 1 || a > MAXV || b < 1 || b > MAXV) continue;
        int ra = find(a), rb = find(b);
        if (ra == rb) {
            cyc[ra] = 1;
        } else {
            fa[ra] = rb;
            mxv[rb] = max(mxv[rb], mxv[ra]);
            cyc[rb] |= cyc[ra];
        }
    }
    int ans = MAXV;
    for (int i = 1; i <= MAXV; ++i) {
        if (find(i) == i && !cyc[i]) ans = min(ans, mxv[i] - 1);
    }
    printf("%d\n", ans);
    return 0;
}
