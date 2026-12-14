#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Edge { int u,v; ll w; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin >> n >> m;
    vector<ll> s(n+1);
    for (int i=1;i<=n;i++) cin >> s[i];
    vector<Edge> edges(m);
    for (int i=0;i<m;i++) {
        int u,v; cin >> u >> v;
        edges[i] = {u,v,max(s[u],s[v])};
    }
    sort(edges.begin(), edges.end(), [](const Edge&a,const Edge&b){ return a.w<b.w; });
    int tot = n;
    vector<int> par(2*n+5,0), lc(2*n+5,0), rc(2*n+5,0);
    vector<ll> val(2*n+5,0), sum(2*n+5,0);
    for (int i=1;i<=n;i++) sum[i]=s[i];
    vector<int> dsu(2*n+5);
    iota(dsu.begin(), dsu.end(), 0);
    function<int(int)> find = [&](int x){ return dsu[x]==x?x:dsu[x]=find(dsu[x]); };
    int root = 1;
    for (auto &e : edges) {
        int ru=find(e.u), rv=find(e.v);
        if (ru==rv) continue;
        ++tot;
        lc[tot]=ru; rc[tot]=rv; val[tot]=e.w;
        sum[tot]=sum[ru]+sum[rv];
        par[ru]=tot; par[rv]=tot;
        dsu[ru]=tot; dsu[rv]=tot; dsu[tot]=tot;
        root=tot;
    }
    vector<char> good(2*n+5,0);
    good[root]=1;
    function<void(int)> dfs = [&](int x) {
        if (lc[x]) {
            good[lc[x]] = good[x] && sum[lc[x]] >= val[x];
            good[rc[x]] = good[x] && sum[rc[x]] >= val[x];
            dfs(lc[x]); dfs(rc[x]);
        }
    };
    dfs(root);
    string ans;
    for (int i=1;i<=n;i++) ans += (good[i]?'1':'0');
    cout << ans << "\n";
    return 0;
}
// Time: O((n+m) log(n+m)), Memory: O(n)
