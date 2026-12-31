#include <bits/stdc++.h>
using namespace std;
int A[200005], state[200005];
int main(){
    int N; scanf("%d",&N);
    for(int i=1;i<=N;i++) scanf("%d",&A[i]);
    for(int i=1;i<=N;i++) state[i]=0;
    for(int i=1;i<=N;i++){
        if(state[i]) continue;
        int v=i; vector<int> path;
        while(!state[v]){ state[v]=1; path.push_back(v); v=A[v]; }
        if(state[v]==1){ int u=v; while(true){ state[u]=3; u=A[u]; if(u==v) break; } }
        for(int p:path) if(state[p]==1) state[p]=2;
    }
    int ans=0; for(int i=1;i<=N;i++) if(state[i]==3) ans++;
    printf("%d\n",ans);
    return 0;
}
