#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(N+2,0));
    vector<int> depth(N+2,0), val(N+2,0), rep(N+1,0);
    // node 0 = empty root
    for(int i=1;i<=N;i++){
        char op; int v; cin >> op >> v;
        if(op=='a'){
            int u = i;
            up[0][u] = rep[v];
            depth[u] = depth[rep[v]] + 1;
            val[u] = i;
            for(int k=1;k<LOG;k++) up[k][u]=up[k-1][up[k-1][u]];
            rep[i]=u;
        } else if(op=='b'){
            cout << val[rep[v]] << '\n';
            rep[i] = up[0][rep[v]];
        } else {
            int w; cin >> w;
            int a=rep[v], b=rep[w];
            if(depth[a]<depth[b]) swap(a,b);
            int diff=depth[a]-depth[b];
            for(int k=0;k<LOG;k++) if(diff>>k&1) a=up[k][a];
            if(a!=b){
                for(int k=LOG-1;k>=0;k--)
                    if(up[k][a]!=up[k][b]){a=up[k][a];b=up[k][b];}
                a=up[0][a];
            }
            cout << depth[a] << '\n';
            rep[i]=rep[v];
        }
    }
    return 0;
}
// Time: O(N log N), Memory: O(N log N)
