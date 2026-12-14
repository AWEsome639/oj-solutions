#include <bits/stdc++.h>
using namespace std;

int n;
long long k;
vector<int> d;
vector<vector<int>> ch;
vector<int> indeg;
vector<char> peeled;

vector<int> tin, tout, dep, eulerAt;
int timer = 0;

struct Fenwick {
    vector<int> t;
    int n;
    Fenwick(int n): n(n), t(n + 2, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    int range(int l, int r) { return sum(r) - sum(l - 1); }
};

int main() {
    scanf("%d %lld", &n, &k);
    d.assign(n + 1, 0);
    ch.assign(n + 1, {});
    indeg.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &d[i]);
        indeg[d[i]]++;
        ch[d[i]].push_back(i);
    }
    peeled.assign(n + 1, 0);
    queue<int> q;
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        peeled[u] = 1;
        int v = d[u];
        if (--indeg[v] == 0) q.push(v);
    }

    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    dep.assign(n + 1, 0);
    eulerAt.assign(n + 1, 0);

    // Iterative DFS over trees attached to cycle roots.
    vector<int> stkNode;
    vector<int> stkIdx;
    for (int root = 1; root <= n; root++) {
        if (peeled[root]) continue;
        if (tin[root]) continue;
        stkNode.push_back(root);
        stkIdx.push_back(0);
        dep[root] = 0;
        tin[root] = ++timer;
        eulerAt[timer] = root;
        while (!stkNode.empty()) {
            int u = stkNode.back();
            int &idx = stkIdx.back();
            if (idx < (int)ch[u].size()) {
                int v = ch[u][idx++];
                if (!peeled[v]) continue; // cycle edge
                dep[v] = dep[u] + 1;
                tin[v] = ++timer;
                eulerAt[timer] = v;
                stkNode.push_back(v);
                stkIdx.push_back(0);
            } else {
                tout[u] = timer;
                stkNode.pop_back();
                stkIdx.pop_back();
            }
        }
    }

    // Offline: descendants within depth dep[u]+k.
    vector<int> byDep(n + 1);
    for (int i = 1; i <= n; i++) byDep[i] = i;
    sort(byDep.begin() + 1, byDep.end(), [&](int a, int b) { return dep[a] < dep[b]; });
    Fenwick bit(n);
    vector<long long> subCnt(n + 1, 0);
    int ptr = 1;
    vector<int> orderNodes(n);
    for (int i = 1; i <= n; i++) orderNodes[i - 1] = i;
    sort(orderNodes.begin(), orderNodes.end(), [&](int a, int b) { return dep[a] < dep[b]; });
    for (int u : orderNodes) {
        while (ptr <= n && dep[byDep[ptr]] <= dep[u] + k) {
            bit.add(tin[byDep[ptr]], 1);
            ptr++;
        }
        subCnt[u] = bit.range(tin[u], tout[u]);
    }

    vector<long long> ans(n + 1, 0);
    vector<char> vis(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        if (peeled[i] || vis[i]) continue;
        vector<int> cyc;
        int u = i;
        while (!vis[u]) { vis[u] = 1; cyc.push_back(u); u = d[u]; }
        int L = cyc.size();
        vector<long long> diff(L + 2, 0);
        auto addArc = [&](int j, long long t) {
            if (t < 0) return;
            int r = (int)((long long)j + min(t, (long long)L - 1));
            if (r < L) { diff[j]++; diff[r + 1]--; }
            else { diff[j]++; diff[L]--; diff[0]++; diff[r - L + 1]--; }
        };
        for (int j = 0; j < L; j++) {
            addArc(j, k); // cycle node itself and forward cycle reach
        }
        // tree nodes attached to this cycle
        for (int j = 0; j < L; j++) {
            int root = cyc[j];
            for (int v : ch[root]) {
                if (!peeled[v]) continue;
                // walk attached tree
                vector<int> tw;
                tw.push_back(v);
                while (!tw.empty()) {
                    int x = tw.back(); tw.pop_back();
                    if (dep[x] <= k) addArc(j, k - dep[x]);
                    for (int y : ch[x]) tw.push_back(y);
                }
            }
        }
        long long cur = 0;
        for (int j = 0; j < L; j++) {
            cur += diff[j];
            ans[cyc[j]] = cur;
        }
    }

    for (int i = 1; i <= n; i++) {
        if (peeled[i]) ans[i] = subCnt[i];
        printf("%lld\n", ans[i]);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
