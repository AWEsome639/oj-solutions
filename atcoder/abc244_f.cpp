#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<int> adj[17];
    for(int i=0;i<M;i++){ int u,v; scanf("%d %d",&u,&v); --u; --v; adj[u].push_back(v); adj[v].push_back(u); }
    int SZ=1<<N;
    vector<short> dist((size_t)SZ*N, -1);
    vector<int> q; q.reserve((size_t)SZ*N);
    for(int v=0;v<N;v++){
        int st=v*SZ+(1<<v);
        if(dist[st]==-1){ dist[st]=1; q.push_back(st); }
    }
    size_t head=0;
    while(head<q.size()){
        int st=q[head++];
        int v=st/SZ, mask=st%SZ;
        int d=dist[st];
        for(int u: adj[v]){
            int nm=mask^(1<<u);
            int ns=u*SZ+nm;
            if(nm==0) continue; // empty sequence corresponds to length 0, skip revisiting empty
            if(dist[ns]==-1){ dist[ns]=d+1; q.push_back(ns); }
        }
    }
    vector<int> best(SZ, -1);
    best[0]=0;
    for(int mask=1;mask<SZ;mask++){
        int b=-1;
        for(int v=0;v<N;v++){
            short d=dist[v*SZ+mask];
            if(d!=-1 && (b==-1 || d<b)) b=d;
        }
        best[mask]=b;
    }
    long long ans=0;
    for(int mask=0;mask<SZ;mask++) if(best[mask]>=0) ans+=best[mask];
    printf("%lld\n",ans);
    return 0;
}
