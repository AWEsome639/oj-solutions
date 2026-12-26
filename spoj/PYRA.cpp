#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        vector<vector<int>> adj(n);
        for(int i=0;i<n-1;i++){
            int a,b; scanf("%d %d",&a,&b);
            adj[a].push_back(b); adj[b].push_back(a);
        }
        vector<int> par(n,-1), order;
        order.reserve(n);
        order.push_back(0);
        for(int idx=0; idx<(int)order.size(); idx++){
            int u=order[idx];
            for(int v: adj[u]) if(v!=par[u]){
                par[v]=u; order.push_back(v);
            }
        }
        vector<ll> len(n,1);
        ll vol=0;
        for(int idx=n-1; idx>=0; idx--){
            int u=order[idx];
            ll sum=1; int c=0;
            for(int v: adj[u]) if(v!=par[u]){ c++; sum+=len[v]+1; }
            len[u]=sum;
            vol+=len[u];
        }
        printf("%lld\n", vol);
    }
    return 0;
}
