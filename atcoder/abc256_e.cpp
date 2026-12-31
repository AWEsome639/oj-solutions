#include <bits/stdc++.h>
using namespace std;
int X[200005]; long long C[200005]; int state[200005];
int main(){
    int N; scanf("%d",&N);
    for(int i=1;i<=N;i++) scanf("%d",&X[i]);
    for(int i=1;i<=N;i++) scanf("%lld",&C[i]);
    long long ans=0;
    for(int i=1;i<=N;i++){
        if(state[i]) continue;
        int v=i; vector<int> path;
        while(!state[v]){ state[v]=1; path.push_back(v); v=X[v]; }
        if(state[v]==1){
            long long best=LLONG_MAX;
            int u=v;
            while(true){ best=min(best,C[u]); u=X[u]; if(u==v) break; }
            ans+=best;
        }
        for(int p:path) state[p]=2;
    }
    printf("%lld\n",ans);
    return 0;
}
