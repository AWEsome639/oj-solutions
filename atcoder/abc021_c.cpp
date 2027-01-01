#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    int a,b; scanf("%d %d",&a,&b); --a;--b;
    int M; scanf("%d",&M);
    vector<vector<int>> g(N);
    for(int i=0;i<M;i++){int x,y; scanf("%d %d",&x,&y); --x;--y; g[x].push_back(y); g[y].push_back(x);}
    vector<int> dist(N,-1); vector<long long> cnt(N,0);
    queue<int> q; dist[a]=0; cnt[a]=1; q.push(a);
    while(!q.empty()){
        int v=q.front(); q.pop();
        for(int u: g[v]){
            if(dist[u]<0){ dist[u]=dist[v]+1; cnt[u]=cnt[v]; q.push(u); }
            else if(dist[u]==dist[v]+1){ cnt[u]=(cnt[u]+cnt[v])%MOD; }
        }
    }
    printf("%lld\n", cnt[b]);
    return 0;
}
