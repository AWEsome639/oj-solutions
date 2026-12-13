#include <bits/stdc++.h>
using namespace std;

struct Edge { int to; long long v, c, s; };

int n;
vector<vector<Edge>> g;
vector<int> dep;
vector<vector<int>> up;
vector<vector<long long>> mn;

struct Node { int lc, rc; long long sum; };
vector<Node> tr;
int newNode(int src) { Node nd = tr[src]; tr.push_back(nd); return (int)tr.size()-1; }

int update(int prev, int l, int r, int pos, long long val) {
    int cur = newNode(prev);
    tr[cur].sum += val;
    if (l == r) return cur;
    int mid = (l+r)/2;
    if (pos <= mid) tr[cur].lc = update(tr[prev].lc, l, mid, pos, val);
    else tr[cur].rc = update(tr[prev].rc, mid+1, r, pos, val);
    return cur;
}

long long query(int node, int l, int r, int ql, int qr) {
    if (!node || ql > r || qr < l) return 0;
    if (ql <= l && r <= qr) return tr[node].sum;
    int mid = (l+r)/2;
    return query(tr[node].lc, l, mid, ql, qr) + query(tr[node].rc, mid+1, r, ql, qr);
}

vector<int> rootVer;
vector<long long> edgeV;
int M;

void bfs() {
    dep.assign(n+1, 0);
    int LOG = 1; while ((1<<LOG) < n) ++LOG;
    up.assign(LOG, vector<int>(n+1, 0));
    mn.assign(LOG, vector<long long>(n+1, LLONG_MAX));
    rootVer.assign(n+1, 0);
    tr.reserve((size_t)n * 25 + 5);
    tr.push_back({0,0,0});
    queue<int> q; q.push(1); dep[1]=0; up[0][1]=0; mn[0][1]=LLONG_MAX;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto &e : g[u]) {
            if (e.to == up[0][u]) continue;
            int v = e.to;
            dep[v] = dep[u]+1;
            up[0][v] = u;
            mn[0][v] = e.s;
            int pos = lower_bound(edgeV.begin(), edgeV.end(), e.v) - edgeV.begin();
            rootVer[v] = update(rootVer[u], 0, M-1, pos, e.c);
            q.push(v);
        }
    }
    for (int k=1; k<LOG; ++k)
        for (int v=1; v<=n; ++v) {
            up[k][v] = up[k-1][ up[k-1][v] ];
            mn[k][v] = min(mn[k-1][v], mn[k-1][ up[k-1][v] ]);
        }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a,b);
    int diff = dep[a]-dep[b];
    for (int k=0; k<(int)up.size(); ++k) if (diff>>k &1) a = up[k][a];
    if (a==b) return a;
    for (int k=(int)up.size()-1; k>=0; --k) if (up[k][a]!=up[k][b]) { a=up[k][a]; b=up[k][b]; }
    return up[0][a];
}

long long minS(int a, int b) {
    long long ans = LLONG_MAX;
    if (dep[a] < dep[b]) swap(a,b);
    int diff = dep[a]-dep[b];
    for (int k=0; k<(int)up.size(); ++k) if (diff>>k &1) { ans=min(ans,mn[k][a]); a=up[k][a]; }
    if (a==b) return ans;
    for (int k=(int)up.size()-1; k>=0; --k) if (up[k][a]!=up[k][b]) {
        ans=min(ans,min(mn[k][a],mn[k][b])); a=up[k][a]; b=up[k][b];
    }
    ans=min(ans,min(mn[0][a],mn[0][b]));
    return ans;
}

long long pathCost(int a, int b, int l, int idx) {
    if (idx < 0) return 0;
    long long sa = query(rootVer[a], 0, M-1, 0, idx);
    long long sb = query(rootVer[b], 0, M-1, 0, idx);
    long long sl = query(rootVer[l], 0, M-1, 0, idx);
    return sa + sb - 2*sl;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    g.assign(n+1, {});
    vector<long long> allV;
    vector<long long> cand;
    for (int i=0; i<n-1; ++i) {
        int x,y; long long v,c,s; cin>>x>>y>>v>>c>>s;
        g[x].push_back({y,v,c,s});
        g[y].push_back({x,v,c,s});
        allV.push_back(v); cand.push_back(v); cand.push_back(s);
    }
    sort(allV.begin(), allV.end());
    allV.erase(unique(allV.begin(), allV.end()), allV.end());
    edgeV = allV;
    M = edgeV.size();
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());
    bfs();
    int q; cin>>q;
    while (q--) {
        int a,b; long long e; cin>>a>>b>>e;
        int l = lca(a,b);
        long long B = minS(a,b);
        int lo = 0, hi = (int)cand.size()-1, ansIdx = -1;
        while (lo <= hi) {
            int mid = (lo+hi)/2;
            if (cand[mid] > B) { hi = mid-1; continue; }
            int pos = lower_bound(edgeV.begin(), edgeV.end(), cand[mid]) - edgeV.begin() - 1;
            long long cost = pathCost(a,b,l,pos);
            if (cost <= e) { ansIdx = mid; lo = mid+1; }
            else hi = mid-1;
        }
        cout << cand[ansIdx] << '\n';
    }
    return 0;
}
// Time: O((n+q) log n), Memory: O(n log n)
