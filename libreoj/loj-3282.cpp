#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll INF = 1e18;
struct Plan { ll t, l, r, c; };
int M;
vector<Plan> a;
vector<ll> f;
vector<char> vis;

vector<ll> mn0, mn1; // key0 = l+t, key1 = l-t
void build(int node, int l, int r) {
    if (l == r) {
        mn0[node] = a[l].l + a[l].t;
        mn1[node] = a[l].l - a[l].t;
        return;
    }
    int mid = (l + r) / 2;
    build(node*2, l, mid);
    build(node*2+1, mid+1, r);
    mn0[node] = min(mn0[node*2], mn0[node*2+1]);
    mn1[node] = min(mn1[node*2], mn1[node*2+1]);
}
void deactivate(int node, int l, int r, int pos) {
    if (l == r) { mn0[node] = mn1[node] = INF; return; }
    int mid = (l + r) / 2;
    if (pos <= mid) deactivate(node*2, l, mid, pos);
    else deactivate(node*2+1, mid+1, r, pos);
    mn0[node] = min(mn0[node*2], mn0[node*2+1]);
    mn1[node] = min(mn1[node*2], mn1[node*2+1]);
}
void query(int node, int l, int r, int ql, int qr, ll thr, int opt, vector<int> &out) {
    if (ql > qr) return;
    ll val = opt == 0 ? mn0[node] : mn1[node];
    if (val > thr) return;
    if (l == r) { out.push_back(l); return; }
    int mid = (l + r) / 2;
    if (ql <= mid) query(node*2, l, mid, ql, qr, thr, opt, out);
    if (qr > mid) query(node*2+1, mid+1, r, ql, qr, thr, opt, out);
}

int main() {
    ll N;
    scanf("%lld%d", &N, &M);
    a.resize(M + 1);
    for (int i = 1; i <= M; i++) scanf("%lld%lld%lld%lld", &a[i].t, &a[i].l, &a[i].r, &a[i].c);
    sort(a.begin() + 1, a.end(), [](const Plan &x, const Plan &y) { return x.t < y.t; });
    f.assign(M + 1, INF);
    vis.assign(M + 1, 0);
    mn0.assign(4 * M + 5, INF);
    mn1.assign(4 * M + 5, INF);
    build(1, 1, M);

    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    for (int i = 1; i <= M; i++) {
        if (a[i].l == 1) {
            f[i] = a[i].c;
            pq.push({f[i], i});
            deactivate(1, 1, M, i);
        }
    }
    while (!pq.empty()) {
        pair<ll,int> top = pq.top(); pq.pop();
        int u = top.second;
        if (vis[u]) continue;
        vis[u] = 1;
        vector<int> nxt;
        // v > u : T_v >= T_u, condition L_v + T_v <= R_u + T_u + 1
        query(1, 1, M, u + 1, M, a[u].r + a[u].t + 1, 0, nxt);
        // v < u : T_v < T_u, condition L_v - T_v <= R_u - T_u + 1
        query(1, 1, M, 1, u - 1, a[u].r - a[u].t + 1, 1, nxt);
        for (int v : nxt) {
            if (f[v] > f[u] + a[v].c) {
                f[v] = f[u] + a[v].c;
                pq.push({f[v], v});
            }
            deactivate(1, 1, M, v);
        }
    }
    ll ans = INF;
    for (int i = 1; i <= M; i++) if (a[i].r == N) ans = min(ans, f[i]);
    if (ans >= INF) printf("-1\n");
    else printf("%lld\n", ans);
    return 0;
}
// Time: O(M log M), Memory: O(M)
