#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = 0x3f3f3f3f3f3f3f3fLL;

struct Edge {
    int from, to, cost;
    Edge(int f, int t, int c): from(f), to(t), cost(c) {}
    inline int To(int u) const { return u == from ? to : from; }
};

int n;
vector<Edge> edges;
vector<vector<int>> G;
vector<int> deg, pre;
vector<ll> d, s;
ll treeAns = 0;

void toposort() {
    queue<int> q;
    for (int i = 0; i < n; i++) if (deg[i] == 1) { d[i] = 0; q.push(i); }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int ei : G[u]) {
            const Edge &e = edges[ei];
            int v = e.To(u);
            if (deg[v] > 1) {
                treeAns = max(treeAns, d[v] + d[u] + e.cost);
                d[v] = max(d[v], d[u] + e.cost);
                if (--deg[v] == 1) q.push(v);
            }
        }
    }
}

vector<int> cir;

void getCir(int x) {
    queue<int> q;
    q.push(x);
    pre[x] = -1; s[x] = 0;
    bool flag = false;
    cir.clear();
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == x) {
            if (!flag) flag = true;
            else break;
        }
        cir.push_back(u);
        for (int ei : G[u]) {
            const Edge &e = edges[ei];
            int v = e.To(u);
            if (ei != pre[u] && deg[v] > 1) {
                s[v] = s[u] + e.cost;
                pre[v] = ei;
                q.push(v);
                break;
            }
        }
    }
}

vector<ll> v1, v2;
vector<int> q1, q2;

ll getAns(int x) {
    getCir(x);
    int k = cir.size();
    ll allLength = s[cir[0]];
    s[cir[0]] = 0;
    v1.assign(2 * k, 0);
    v2.assign(2 * k, 0);
    for (int i = 0; i < k; i++) {
        v1[i] = s[cir[i]] + d[cir[i]];
        v2[i] = -s[cir[i]] + d[cir[i]];
    }
    for (int i = 0; i < k; i++) {
        v1[i + k] = (s[cir[i]] + allLength) + d[cir[i]];
        v2[i + k] = -(s[cir[i]] + allLength) + d[cir[i]];
    }

    int l1 = 0, r1 = 0, l2 = 0, r2 = 0, last = -1;
    q1.assign(2 * k + 5, 0);
    q2.assign(2 * k + 5, 0);
    ll ans = INF;
    for (int i = 0; i < k; i++) {
        while (r1 - l1 >= 1 && v1[i] >= v1[q1[r1 - 1]]) r1--;
        q1[r1++] = i;
    }
    for (int i = 0; i < q1[l1]; i++) {
        while (r2 - l2 >= 1 && v2[i] >= v2[q2[r2 - 1]]) r2--;
        q2[r2++] = i;
    }
    last = q1[l1];
    ans = v1[q1[l1]] + v2[q2[l2]];
    for (int i = 1; i < k; i++) {
        while (r1 - l1 >= 1 && q1[l1] < i) l1++;
        while (r2 - l2 >= 1 && q2[l2] < i) l2++;
        while (r1 - l1 >= 1 && v1[i + k - 1] >= v1[q1[r1 - 1]]) r1--;
        q1[r1++] = i + k - 1;
        for (int j = last; j < q1[l1]; j++) {
            while (r2 - l2 >= 1 && v2[j] >= v2[q2[r2 - 1]]) r2--;
            q2[r2++] = j;
        }
        last = q1[l1];
        ans = min(ans, v1[q1[l1]] + v2[q2[l2]]);
    }
    return ans;
}

int main() {
    scanf("%d", &n);
    G.assign(n, {});
    deg.assign(n, 0);
    pre.assign(n, -1);
    d.assign(n, 0);
    s.assign(n, 0);
    for (int i = 0; i < n; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        u--; v--;
        edges.push_back(Edge(u, v, w));
        G[u].push_back(edges.size() - 1);
        G[v].push_back(edges.size() - 1);
        deg[u]++; deg[v]++;
    }
    toposort();
    ll ans = 0;
    for (int i = 0; i < n; i++) if (deg[i] > 1) { ans = getAns(i); break; }
    printf("%.1f\n", (double)max(treeAns, ans) / 2.0);
    return 0;
}
// Time: O(N), Memory: O(N)
