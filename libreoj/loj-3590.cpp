#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG = 18;

int up[LOG][MAXN];
int depth[MAXN], comp[MAXN];
int epA[MAXN], epB[MAXN];
int nodeCnt = 0;

int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int k = 0; k < LOG; ++k) if (diff >> k & 1) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k) {
        if (up[k][u] != up[k][v]) {
            u = up[k][u];
            v = up[k][v];
        }
    }
    return up[0][u];
}

int dist(int u, int v) {
    int w = lca(u, v);
    return depth[u] + depth[v] - 2 * depth[w];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    cin >> Q;
    for (int i = 0; i < LOG; ++i)
        for (int j = 0; j < MAXN; ++j) up[i][j] = 0;

    while (Q--) {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'B') {
            ++nodeCnt;
            int u = nodeCnt;
            if (x == -1) {
                depth[u] = 0;
                comp[u] = u;
                epA[u] = u;
                epB[u] = u;
                up[0][u] = 0;
            } else {
                int c = comp[x];
                comp[u] = c;
                depth[u] = depth[x] + 1;
                up[0][u] = x;
                for (int k = 1; k < LOG; ++k)
                    up[k][u] = up[k-1][up[k-1][u]];
                int a = epA[c], b = epB[c];
                int da = dist(u, a), db = dist(u, b), dd = dist(a, b);
                int best = max(dd, max(da, db));
                if (best == dd) {
                    epA[c] = a; epB[c] = b;
                } else if (best == da) {
                    epA[c] = u; epB[c] = a;
                } else {
                    epA[c] = u; epB[c] = b;
                }
            }
        } else {
            int c = comp[x];
            cout << max(dist(x, epA[c]), dist(x, epB[c])) << '\n';
        }
    }
    return 0;
}
// Time: O(Q log Q), Memory: O(Q log Q)
