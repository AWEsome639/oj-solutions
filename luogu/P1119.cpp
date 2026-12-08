#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2)return 0;
    vector<ll> t(N);
    for(int i=0;i<N;i++){ if(scanf("%lld",&t[i])!=1) return 0; }
    vector<vector<ll>> d(N, vector<ll>(N, INF));
    for(int i=0;i<N;i++) d[i][i]=0;
    for(int e=0;e<M;e++){
        int u,v; ll w;
        if(scanf("%d %d %lld",&u,&v,&w)!=3) return 0;
        if(w<d[u][v]){ d[u][v]=w; d[v][u]=w; }
    }
    int Q; if(scanf("%d",&Q)!=1)return 0;
    int k=0;   // 已加入的（可作中转的）村庄数
    while(Q--){
        int x,y; ll tq;
        if(scanf("%d %d %lld",&x,&y,&tq)!=3) return 0;
        // 把所有 t_i <= tq 的村庄加入中转
        while(k<N && t[k]<=tq){
            for(int i=0;i<N;i++){
                if(d[i][k]>=INF) continue;
                for(int j=0;j<N;j++){
                    if(d[k][j]>=INF) continue;
                    if(d[i][k]+d[k][j]<d[i][j]) d[i][j]=d[i][k]+d[k][j];
                }
            }
            k++;
        }
        if(t[x]>tq || t[y]>tq) printf("-1\n");
        else if(d[x][y]>=INF) printf("-1\n");
        else printf("%lld\n", d[x][y]);
    }
    return 0;
}
