#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    char v1c, v2c; int k; long long p;
    if (scanf(" %c %c", &v1c, &v2c) != 2) return 0;
    scanf("%d %lld", &k, &p);
    int v1 = v1c-'A', v2 = v2c-'A';
    int adj[8][3]; int deg[8];
    int eu[12]={0,1,2,3,4,5,6,7,0,1,2,3};
    int ev[12]={1,2,3,0,5,6,7,4,4,5,6,7};
    memset(deg,0,sizeof(deg));
    for(int e=0;e<12;e++){ adj[eu[e]][deg[eu[e]]++]=ev[e]; adj[ev[e]][deg[ev[e]]++]=eu[e]; }
    // states: directed edges (u->v)
    int sid[8][8]; memset(sid,-1,sizeof(sid));
    int ns=0;
    for(int e=0;e<12;e++){ sid[eu[e]][ev[e]]=ns++; sid[ev[e]][eu[e]]=ns++; }
    vector<vector<ll>> M(ns, vector<ll>(ns,0));
    for(int e=0;e<12;e++){
        for(int dir=0; dir<2; dir++){
            int u = dir? ev[e] : eu[e];
            int v = dir? eu[e] : ev[e];
            int s=sid[u][v];
            for(int t=0;t<deg[v];t++){ int w=adj[v][t]; if(w==u) continue; M[s][sid[v][w]] = (M[s][sid[v][w]]+1)%p; }
        }
    }
    vector<ll> cur(ns,0);
    if(k==0){ printf("%lld\n", v1==v2?1%p:0LL); return 0; }
    for(int t=0;t<deg[v1];t++){ cur[sid[v1][adj[v1][t]]] = (cur[sid[v1][adj[v1][t]]]+1)%p; }
    ll e=k-1;
    vector<vector<ll>> base=M, res(ns, vector<ll>(ns,0));
    for(int i=0;i<ns;i++) res[i][i]=1%p;
    while(e>0){
        if(e&1){
            vector<vector<ll>> tmp(ns, vector<ll>(ns,0));
            for(int i=0;i<ns;i++) for(int t=0;t<ns;t++){ if(!res[i][t]) continue; ll a=res[i][t]; for(int jj=0;jj<ns;jj++){ if(!base[t][jj]) continue; tmp[i][jj]=(tmp[i][jj]+a*base[t][jj])%p; } }
            res=tmp;
        }
        vector<vector<ll>> sq(ns, vector<ll>(ns,0));
        for(int i=0;i<ns;i++) for(int t=0;t<ns;t++){ if(!base[i][t]) continue; ll a=base[i][t]; for(int jj=0;jj<ns;jj++){ if(!base[t][jj]) continue; sq[i][jj]=(sq[i][jj]+a*base[t][jj])%p; } }
        base=sq;
        e>>=1;
    }
    vector<ll> fin(ns,0);
    for(int i=0;i<ns;i++){ if(!cur[i]) continue; ll a=cur[i]; for(int jj=0;jj<ns;jj++){ if(!res[i][jj]) continue; fin[jj]=(fin[jj]+a*res[i][jj])%p; } }
    ll ans=0;
    for(int e2=0;e2<12;e2++){
        int u=eu[e2], v=ev[e2];
        if(v==v2) ans=(ans+fin[sid[u][v]])%p;
        if(u==v2) ans=(ans+fin[sid[v][u]])%p;
    }
    ans%=p;
    printf("%lld\n", ans);
    return 0;
}
