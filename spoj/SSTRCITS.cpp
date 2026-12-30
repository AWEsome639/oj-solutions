#include <cstdio>
#include <vector>
using namespace std;
static const long long MOD=100000007LL;
static vector<int> adj[405];
static vector<long long> A0[405], A1[405];
static int K;
static void dfs(int v,int par){
    vector<long long> P(K+1,0), Q(K+1,0);
    P[0]=1;
    for(int c=0;c<(int)adj[v].size();c++){
        int u=adj[v][c];
        if(u==par) continue;
        dfs(u,v);
        vector<long long> sum(K+1,0);
        for(int i=0;i<=K;i++) sum[i]=(A0[u][i]+A1[u][i])%MOD;
        vector<long long> NP(K+1,0), NQ(K+1,0);
        for(int i=0;i<=K;i++){
            if(!P[i]) continue;
            for(int j=0;j+i<=K;j++){
                if(sum[j]) NP[i+j]=(NP[i+j]+P[i]*sum[j])%MOD;
                if(j+1+i<=K && A0[u][j]) NQ[i+j+1]=(NQ[i+j+1]+P[i]*A0[u][j])%MOD;
            }
        }
        for(int i=0;i<=K;i++){
            if(!Q[i]) continue;
            for(int j=0;j+i<=K;j++) if(sum[j]) NQ[i+j]=(NQ[i+j]+Q[i]*sum[j])%MOD;
        }
        P=NP; Q=NQ;
    }
    A0[v]=P; A1[v]=Q;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,R; scanf("%d %d %d",&N,&R,&K);
        for(int i=1;i<=N;i++) adj[i].clear();
        for(int i=0;i<R;i++){ int u,v; scanf("%d %d",&u,&v); adj[u].push_back(v); adj[v].push_back(u); }
        dfs(1,0);
        long long ans=(A0[1][K]+A1[1][K])%MOD;
        printf("%lld\n", ans%MOD);
    }
    return 0;
}
