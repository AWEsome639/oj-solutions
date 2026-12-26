#include <bits/stdc++.h>
using namespace std;

static int parent_[200005];
static int sz_[200005];
static int edges_[200005];
static char determined_[200005];

int findroot(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];
        x = parent_[x];
    }
    return x;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) {
        parent_[i] = i; sz_[i] = 1; edges_[i] = 0; determined_[i] = 0;
    }
    long long known = 0;
    for (int i = 0; i < m; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        int rx = findroot(x), ry = findroot(y);
        if (rx == ry) {
            edges_[rx]++;
            if (!determined_[rx] && edges_[rx] >= sz_[rx]) {
                determined_[rx] = 1;
                known += sz_[rx];
            }
        } else {
            if (determined_[rx]) known -= sz_[rx];
            if (determined_[ry]) known -= sz_[ry];
            if (sz_[rx] < sz_[ry]) { int t = rx; rx = ry; ry = t; }
            parent_[ry] = rx;
            sz_[rx] += sz_[ry];
            edges_[rx] += edges_[ry] + 1;
            determined_[rx] = (edges_[rx] >= sz_[rx]) ? 1 : 0;
            if (determined_[rx]) known += sz_[rx];
        }
        printf("%lld\n", known);
    }
    return 0;
}
