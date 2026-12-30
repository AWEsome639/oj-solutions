#include <cstdio>
#include <algorithm>
static int dpos[130], price[130];
static long long dp[130][205];
int main(){
    int D; if(scanf("%d",&D)!=1) return 0;
    int cnt=1; dpos[0]=0; price[0]=1000000;
    int p,q;
    while(scanf("%d %d",&p,&q)==2){ dpos[cnt]=p; price[cnt]=q; cnt++; }
    dpos[cnt]=D; price[cnt]=1000000; cnt++;
    const long long INF=(long long)1e18;
    for(int i=0;i<cnt;i++) for(int f=0;f<=200;f++) dp[i][f]=INF;
    dp[0][100]=0;
    for(int i=0;i+1<cnt;i++){
        int dist=dpos[i+1]-dpos[i];
        int canBuy = (price[i]<1000000)?1:0;
        for(int f=0;f<=200;f++){
            if(dp[i][f]>=INF) continue;
            int bmax = canBuy?200-f:0;
            for(int b=0;b<=bmax;b++){
                int tf=f+b;
                if(tf<dist) continue;
                long long c=dp[i][f]+(long long)b*price[i];
                int nf=tf-dist;
                if(c<dp[i+1][nf]) dp[i+1][nf]=c;
            }
        }
    }
    long long best=INF;
    for(int f=100;f<=200;f++) best=std::min(best, dp[cnt-1][f]);
    if(best>=INF) printf("Impossible\n"); else printf("%lld\n", best);
    return 0;
}
