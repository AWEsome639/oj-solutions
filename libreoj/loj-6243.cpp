#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 1005;
typedef bitset<MAXN> BS;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> L(n);
    for (int i = 0; i < n; i++) {
        char buf[MAXN];
        scanf("%s", buf);
        L[i] = buf;
    }
    // Symbolic chase: each cell value is affine GF(2) expression in x_0..x_{n-1}.
    // bits 0..n-1 = variable coefficients, bit n = constant term.
    vector<BS> prev(n), cur(n), nxt(n);
    for (int c = 0; c < n; c++) cur[c].set(c);
    for (int r = 0; r < n - 1; r++) {
        for (int c = 0; c < n; c++) {
            BS val = cur[c] ^ prev[c];
            if (c > 0) val ^= cur[c - 1];
            if (c + 1 < n) val ^= cur[c + 1];
            if (L[r][c] == '#') val.flip(n);
            nxt[c] = val;
        }
        prev.swap(cur);
        cur.swap(nxt);
    }
    vector<BS> eq(n);
    for (int c = 0; c < n; c++) {
        BS e = cur[c] ^ prev[c];
        if (c > 0) e ^= cur[c - 1];
        if (c + 1 < n) e ^= cur[c + 1];
        if (L[n - 1][c] == '#') e.flip(n);
        eq[c] = e;
    }
    vector<int> where(n, -1);
    int rank = 0;
    for (int col = 0; col < n && rank < n; col++) {
        int sel = -1;
        for (int i = rank; i < n; i++) if (eq[i][col]) { sel = i; break; }
        if (sel == -1) continue;
        swap(eq[rank], eq[sel]);
        for (int i = 0; i < n; i++) {
            if (i != rank && eq[i][col]) eq[i] ^= eq[rank];
        }
        where[col] = rank++;
    }
    for (int i = 0; i < n; i++) {
        bool any = false;
        for (int c = 0; c < n; c++) if (eq[i][c]) { any = true; break; }
        if (!any && eq[i][n]) { puts("No solution"); return 0; }
    }
    vector<char> x(n, 0);
    for (int c = 0; c < n; c++) if (where[c] != -1) x[c] = eq[where[c]][n] ? 1 : 0;
    vector<string> out(n, string(n, '.'));
    vector<char> pv(n, 0), cu(n, 0), nx(n, 0);
    for (int c = 0; c < n; c++) { cu[c] = x[c]; if (cu[c]) out[0][c] = '#'; }
    for (int r = 0; r < n - 1; r++) {
        for (int c = 0; c < n; c++) {
            int val = cu[c] ^ pv[c];
            if (c > 0) val ^= cu[c - 1];
            if (c + 1 < n) val ^= cu[c + 1];
            if (L[r][c] == '#') val ^= 1;
            nx[c] = (char)val;
            if (val) out[r + 1][c] = '#';
        }
        pv.swap(cu);
        cu.swap(nx);
    }
    for (int i = 0; i < n; i++) puts(out[i].c_str());
    return 0;
}
