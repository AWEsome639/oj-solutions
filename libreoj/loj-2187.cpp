#include <bits/stdc++.h>
using namespace std;

// Shoi2014 tri-neuron tree: each internal cell outputs majority of three inputs.
// On a leaf flip, climb ancestors and stop at the first cell whose output
// does not change.

const int MAXN = 500005;

int n, q;
int ch[MAXN][3];
int fa[MAXN];
int leafParent[MAXN * 2]; // parent cell of external leaf (id - n)
int cnt1[MAXN];           // number of 1-valued children
int out[MAXN];            // cell output
int val[MAXN * 2];        // external leaf values, index = id - n

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        for (int t = 0; t < 3; ++t) {
            int x;
            cin >> x;
            ch[i][t] = x;
            if (x <= n) {
                fa[x] = i;
            } else {
                leafParent[x - n] = i;
            }
        }
    }

    int leaves = 2 * n + 1;
    for (int i = 1; i <= leaves; ++i) cin >> val[i];

    // Bottom-up evaluation via iterative DFS (avoid recursion depth overflow).
    vector<int> order;
    vector<int> stk;
    stk.push_back(1);
    vector<bool> visited(n + 1, false);
    while (!stk.empty()) {
        int u = stk.back();
        if (visited[u]) {
            stk.pop_back();
            order.push_back(u);
            continue;
        }
        visited[u] = true;
        for (int t = 0; t < 3; ++t) {
            int v = ch[u][t];
            if (v <= n) stk.push_back(v);
        }
    }

    for (int idx = 0; idx < (int)order.size(); ++idx) {
        int u = order[idx];
        int c = 0;
        for (int t = 0; t < 3; ++t) {
            int v = ch[u][t];
            int vv = (v <= n) ? out[v] : val[v - n];
            if (vv == 1) ++c;
        }
        cnt1[u] = c;
        out[u] = (c >= 2) ? 1 : 0;
    }

    cin >> q;
    while (q--) {
        int x;
        cin >> x;
        int k = x - n;
        int old = val[k];
        val[k] = 1 - old;

        int p = leafParent[k];
        if (old == 0) {
            // leaf 0 -> 1
            while (p != 0) {
                ++cnt1[p];
                if (out[p] == 0 && cnt1[p] == 2) {
                    out[p] = 1;
                    p = fa[p];
                } else {
                    break;
                }
            }
        } else {
            // leaf 1 -> 0
            while (p != 0) {
                --cnt1[p];
                if (out[p] == 1 && cnt1[p] == 1) {
                    out[p] = 0;
                    p = fa[p];
                } else {
                    break;
                }
            }
        }
        cout << out[1] << '\n';
    }
    return 0;
}
