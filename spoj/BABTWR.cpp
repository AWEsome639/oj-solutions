#include <bits/stdc++.h>
using namespace std;

struct Ori { int a, b, h; };
vector<Ori> oris;
int memo[200];

int dfs(int i) {
    if (memo[i] >= 0) return memo[i];
    int best = 0;
    for (int j = 0; j < (int)oris.size(); j++) {
        if (oris[j].a < oris[i].a && oris[j].b < oris[i].b) {
            int v = dfs(j);
            if (v > best) best = v;
        }
    }
    return memo[i] = oris[i].h + best;
}

int main() {
    int n;
    while (scanf("%d", &n) == 1 && n) {
        oris.clear();
        for (int i = 0; i < n; i++) {
            int x, y, z;
            scanf("%d %d %d", &x, &y, &z);
            int dims[3] = {x, y, z};
            for (int k = 0; k < 3; k++) {
                int h = dims[k];
                int p = dims[(k + 1) % 3], q = dims[(k + 2) % 3];
                if (p > q) swap(p, q);
                oris.push_back({p, q, h});
            }
        }
        memset(memo, -1, sizeof(memo));
        int ans = 0;
        for (int i = 0; i < (int)oris.size(); i++) {
            int v = dfs(i);
            if (v > ans) ans = v;
        }
        printf("%d\n", ans);
    }
    return 0;
}
