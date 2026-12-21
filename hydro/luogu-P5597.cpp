#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 2005;
static const int MAXQ = 4100;

int lc[MAXN], rc[MAXN], fa[MAXN], from[MAXN];
int n = 0;

// Build the treasure tree from its preorder degree string.
int build(const string &s, int &p) {
    int u = ++n;
    char c = s[p++];
    if (c == '1' || c == '3') {
        int v = build(s, p);
        lc[u] = v; fa[v] = u; from[v] = 0;
    }
    if (c == '2' || c == '3') {
        int v = build(s, p);
        rc[u] = v; fa[v] = u; from[v] = 1;
    }
    return u;
}

int ql[MAXQ], qr[MAXQ], qn;

// Merge the subtree of u into the virtual tree.
// "stop" is the next node on the repeated path; its subtree is handled in
// the next round, so the node itself is created but not expanded here.
void insert_subtree(int &q, int u, int stop) {
    if (q == 0) { q = ++qn; ql[q] = qr[q] = 0; }
    if (u == stop) return;
    if (lc[u]) insert_subtree(ql[q], lc[u], stop);
    if (rc[u]) insert_subtree(qr[q], rc[u], stop);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    int pos = 0;
    build(s, pos);

    int ans = 2 * (n - 1);   // closed tour as a safe upper bound

    for (int target = 1; target <= n; ++target) {
        // Path from the root to "target", stored as directions.
        int path[MAXN], d = 0;
        for (int x = target; x != 1; x = fa[x]) path[d++] = from[x];
        reverse(path, path + d);
        if (d == 0) continue;   // the closed tour is already in ans

        qn = 1; ql[1] = qr[1] = 0;
        int rk = 1;             // current start of one repetition
        while (rk != 0) {
            int nxt = rk;       // next start: follow the whole path once
            for (int i = 0; i < d; ++i) {
                nxt = (path[i] == 0) ? lc[nxt] : rc[nxt];
                if (nxt == 0) break;
            }
            int root = 1;
            insert_subtree(root, rk, nxt);
            rk = nxt;
        }

        // A walk covering all edges of the virtual tree, ending at depth d.
        ans = min(ans, 2 * (qn - 1) - d);
    }

    cout << ans << '\n';
    return 0;
}
