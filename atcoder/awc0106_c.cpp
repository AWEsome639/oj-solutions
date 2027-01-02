#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, Q; cin >> N >> Q;
    vector<long long> X(N), Y(N);
    for (int i=0;i<N;i++) cin >> X[i] >> Y[i];
    vector<vector<int>> adj(N);
    for (int j=0;j<N-1;j++){
        int u,v; cin >> u >> v; --u; --v;
        adj[u].push_back(v); adj[v].push_back(u);
    }
    vector<int> par(N, -1), dep(N, 0);
    {
        vector<int> q; q.push_back(0); par[0] = -1;
        for (size_t h=0; h<q.size(); h++){
            int v = q[h];
            for (int nb : adj[v]) if (nb != par[v]){ par[nb] = v; dep[nb] = dep[v]+1; q.push_back(nb); }
        }
    }
    vector<char> inv(N, 0);
    long long S = 0;
    auto cost = [&](int u, int v)->long long {
        long long xu = inv[u] ? -X[u] : X[u];
        long long yu = inv[u] ? -Y[u] : Y[u];
        long long xv = inv[v] ? -X[v] : X[v];
        long long yv = inv[v] ? -Y[v] : Y[v];
        return llabs(xu-xv) + llabs(yu-yv);
    };
    string line;
    getline(cin, line);
    for (int qi=0; qi<Q; qi++){
        getline(cin, line);
        istringstream iss(line);
        int t; iss >> t;
        if (t == 1){
            int c; iss >> c; --c; inv[c] ^= 1;
        } else if (t == 2){
            long long W; iss >> W; S += W;
        } else {
            int a,b; iss >> a >> b; --a; --b;
            vector<int> pa, pb;
            int x = a, y = b;
            while (dep[x] > dep[y]){ pa.push_back(x); x = par[x]; }
            while (dep[y] > dep[x]){ pb.push_back(y); y = par[y]; }
            while (x != y){ pa.push_back(x); pb.push_back(y); x = par[x]; y = par[y]; }
            pa.push_back(x);
            vector<int> path = pa;
            for (int i=(int)pb.size()-1;i>=0;i--) path.push_back(pb[i]);
            long long tot = 0;
            for (size_t i=0;i+1<path.size();i++) tot += cost(path[i], path[i+1]);
            tot += S * (long long)path.size();
            cout << tot << "\n";
        }
    }
    return 0;
}
