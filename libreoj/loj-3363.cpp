#include <bits/stdc++.h>
using namespace std;

const long long NEG = -(1LL << 60);

int n;
vector<vector<int>> g;
vector<int> par;
vector<char> gen;
vector<long long> A, B, C, D;

int main() {
    scanf("%d", &n);
    g.assign(n + 1, {});
    par.assign(n + 1, 0);
    for (int i = 0; i < n - 1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    char buf[200005];
    scanf("%s", buf);
    gen.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) gen[i] = (buf[i - 1] == '1');

    vector<int> order, st;
    st.push_back(1);
    par[1] = 0;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : g[u]) if (v != par[u]) { par[v] = u; st.push_back(v); }
    }

    A.assign(n + 1, 0); B.assign(n + 1, 0);
    C.assign(n + 1, 0); D.assign(n + 1, 0);

    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        long long base = 0, m1 = NEG, m2 = NEG, sumPos = 0;
        int cnt = 0, cntPos = 0;
        for (int v : g[u]) {
            if (v == par[u]) continue;
            cnt++;
            base += A[v];
            long long d = C[v] - A[v];
            if (d > 0) { sumPos += d; cntPos++; }
            if (d > m1) { m2 = m1; m1 = d; }
            else if (d > m2) { m2 = d; }
        }
        long long rLeaf = gen[u] ? 1 : 0;
        long long rInt = gen[u] ? -1 : 0;

        A[u] = base;
        B[u] = base + sumPos;

        long long c0 = base + rLeaf;
        long long c1 = NEG;
        if (cnt >= 1) {
            long long sel = (cntPos >= 1) ? sumPos : m1;
            c1 = base + rInt + sel;
        }
        C[u] = max(c0, c1);

        long long d0 = base + rLeaf;
        long long d1 = base + rLeaf + (cnt >= 1 ? max(0LL, m1) : 0);
        long long d2 = NEG;
        if (cnt >= 2) {
            long long sel = (cntPos >= 2) ? sumPos : m1 + m2;
            d2 = base + rInt + sel;
        }
        D[u] = max(d0, max(d1, d2));
    }

    printf("%lld\n", max(A[1], D[1]));
    return 0;
}
// Time: O(n), Memory: O(n)
