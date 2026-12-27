#include <bits/stdc++.h>
using namespace std;

// DSU (Disjoint Set Union) / Union-Find structure
struct DSU {
    vector<int> par, rank;
    DSU(int n) : par(n+1), rank(n+1, 0) {
        for(int i=0; i<=n; ++i) par[i]=i;
    }
    int find(int x) {
        if(par[x]!=x) par[x]=find(par[x]);
        return par[x];
    }
    bool unite(int x, int y) {
        int xr=find(x), yr=find(y);
        if(xr==yr) return false;
        if(rank[xr]<rank[yr]) par[xr]=yr;
        else {
            par[yr]=xr;
            if(rank[xr]==rank[yr]) rank[xr]++;
        }
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while(T--) {
        int P, R;
        cin >> P >> R;
        DSU dsu(P);
        int square_cnt = 0;
        for(int i=0; i<R; ++i) {
            int u, v;
            cin >> u >> v;
            if(!dsu.unite(u, v)) {
                // Already connected, would form a cycle (square)
                square_cnt++;
            }
        }
        cout << square_cnt << '\n';
    }
    return 0;
}
