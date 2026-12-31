#include <bits/stdc++.h>
using namespace std;
int A[200005], state[200005];
long long cnt[200005];
vector<int> rev[200005];
int main(){
    int N; scanf("%d",&N);
    for(int i=1;i<=N;i++){scanf("%d",&A[i]); rev[A[i]].push_back(i);}
    for(int i=1;i<=N;i++) state[i]=0;
    for(int i=1;i<=N;i++){
        if(state[i]) continue;
        int v=i; vector<int> path;
        while(!state[v]){ state[v]=1; path.push_back(v); v=A[v]; }
        if(state[v]==1){
            vector<int> cyc; int u=v;
            while(true){ cyc.push_back(u); u=A[u]; if(u==v) break; }
            long long L=cyc.size();
            for(int x:cyc){ cnt[x]=L; state[x]=2; }
        }
        for(int p:path) if(state[p]==1) state[p]=2;
    }
    // propagate counts backwards along reversed edges for non-cycle nodes
    // topological: nodes with cnt 0 are trees; process by decreasing distance: use BFS from cycles
    queue<int> q;
    for(int i=1;i<=N;i++) if(cnt[i]>0) q.push(i);
    while(!q.empty()){
        int u=q.front(); q.pop();
        for(int p: rev[u]) if(cnt[p]==0){ cnt[p]=cnt[u]+1; q.push(p); }
    }
    long long ans=0;
    for(int i=1;i<=N;i++) ans+=cnt[i];
    printf("%lld\n",ans);
    return 0;
}
