#include <cstdio>
#include <cstring>
typedef long long ll;
static const int MOD=1000000007;
int K;
ll dp[105][305], nd[105][305], cum[105];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,P; scanf("%d %d %d",&N,&K,&P);
        if(P>=N || P>K-1){ printf("0\n"); continue; }
        memset(dp,0,sizeof(dp));
        for(int v=1;v<=K;v++) dp[0][v]=1;
        for(int i=1;i<N;i++){
            memset(nd,0,sizeof(nd));
            memset(cum,0,sizeof(cum));
            for(int v=1;v<=K;v++){
                for(int p=0;p<=P;p++){
                    ll x=dp[p][v];
                    if(x){
                        nd[p][v]=(nd[p][v]+x*v)%MOD;
                        if(p<P) nd[p+1][v]=(nd[p+1][v]+cum[p])%MOD;
                    } else if(p<P) { if(cum[p]) nd[p+1][v]=(nd[p+1][v]+cum[p])%MOD; }
                }
                for(int p=0;p<=P;p++){ cum[p]+=dp[p][v]; if(cum[p]>=MOD) cum[p]-=MOD; }
            }
            memcpy(dp,nd,sizeof(nd));
        }
        ll ans=0;
        for(int v=1;v<=K;v++){ ans+=dp[P][v]; if(ans>=MOD) ans-=MOD; }
        printf("%lld\n",ans);
    }
    return 0;
}
