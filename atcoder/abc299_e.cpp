#include <bits/stdc++.h>
using namespace std;
vector<int> g[2005];
int P[2005], Dd[2005];
int main(){
    int N,M; scanf("%d %d",&N,&M);
    for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);g[u].push_back(v);g[v].push_back(u);}
    int K; scanf("%d",&K);
    for(int i=0;i<K;i++) scanf("%d %d",&P[i],&Dd[i]);
    vector<char> white(N+1,0);
    vector<int> dist(N+1);
    for(int i=0;i<K;i++){
        fill(dist.begin(),dist.end(),-1);
        queue<int> q; q.push(P[i]); dist[P[i]]=0;
        while(!q.empty()){
            int u=q.front(); q.pop();
            for(int v:g[u]) if(dist[v]<0){ dist[v]=dist[u]+1; q.push(v); }
        }
        for(int v=1;v<=N;v++) if(dist[v]>=0 && dist[v]<Dd[i]) white[v]=1;
    }
    string S(N,'1');
    int black=0;
    for(int v=1;v<=N;v++){ if(white[v]) S[v-1]='0'; else black++; }
    if(black==0){ printf("No\n"); return 0; }
    for(int i=0;i<K;i++){
        fill(dist.begin(),dist.end(),-1);
        queue<int> q; q.push(P[i]); dist[P[i]]=0;
        while(!q.empty()){
            int u=q.front(); q.pop();
            for(int v:g[u]) if(dist[v]<0){ dist[v]=dist[u]+1; q.push(v); }
        }
        int best=INT_MAX;
        for(int v=1;v<=N;v++) if(S[v-1]=='1') best=min(best,dist[v]);
        if(best!=Dd[i]){ printf("No\n"); return 0; }
    }
    printf("Yes\n%s\n",S.c_str());
    return 0;
}
