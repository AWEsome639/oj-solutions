#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> g;
vector<int> dfn, low, comp, stk;
vector<char> ins;
int timer = 0, scc = 0;

void tarjan(int u) {
    dfn[u] = low[u] = ++timer;
    stk.push_back(u);
    ins[u] = 1;
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        ++scc;
        while (true) {
            int x = stk.back(); stk.pop_back();
            ins[x] = 0;
            comp[x] = scc;
            if (x == u) break;
        }
    }
}

int main() {
    scanf("%d", &n);
    vector<bitset<5005>> know(n + 1);
    for (int i = 1; i <= n; i++) {
        int k; scanf("%d", &k);
        while (k--) {
            int j; scanf("%d", &j);
            know[i][j] = 1;
        }
    }
    int N = 2 * n;
    g.assign(N + 1, {});
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (know[i][j]) {
                // x_i or x_j: not both conspirator
                g[i + n].push_back(j);
                g[j + n].push_back(i);
            } else {
                // not both logistics
                g[i].push_back(j + n);
                g[j].push_back(i + n);
            }
        }
    }
    dfn.assign(N + 1, 0);
    low.assign(N + 1, 0);
    comp.assign(N + 1, 0);
    ins.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        if (!dfn[i]) tarjan(i);
    }
    vector<char> logi(n + 1); // true: logistics, false: conspirator
    bool ok = true;
    for (int i = 1; i <= n; i++) {
        if (comp[i] == comp[i + n]) { ok = false; break; }
        logi[i] = comp[i] < comp[i + n];
    }
    if (!ok) { printf("0\n"); return 0; }

    int cntL = 0, cntC = 0;
    for (int i = 1; i <= n; i++) {
        if (logi[i]) cntL++; else cntC++;
    }
    vector<int> num(n + 1, 0);
    vector<int> conflict(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) continue;
            if (logi[i] && !logi[j]) {
                if (know[i][j]) { num[i]++; conflict[i] = j; }
            } else if (!logi[i] && logi[j]) {
                if (!know[i][j]) { num[i]++; conflict[i] = j; }
            }
        }
    }
    int c0 = 0, i0 = 0;
    for (int i = 1; i <= n; i++) {
        if (num[i] == 0) {
            if (logi[i]) c0++; else i0++;
        }
    }
    long long ans = 1; // original partition
    if (cntL > 1) ans += c0;
    if (cntC > 1) ans += i0;
    ans += 1LL * c0 * i0;
    for (int i = 1; i <= n; i++) {
        if (num[i] == 1) {
            int j = conflict[i];
            if (num[j] == 0) ans++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n^2), Memory: O(n^2)
