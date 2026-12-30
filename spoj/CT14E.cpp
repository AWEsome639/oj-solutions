#include <cstdio>
#include <cstring>
long long dp[21][5][2][11][11];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n,t; scanf("%d %d",&n,&t);
        memset(dp,0,sizeof(dp));

        for(int y=1;y<=4;y++) for(int ny=1;ny<=4;ny++){
            if(ny==y) continue;
            dp[2][ny][ny>y?1:0][0][0]+=1;
        }
        for(int i=2;i<n;i++) for(int y=1;y<=4;y++) for(int d=0;d<2;d++) for(int a=0;a<=t;a++) for(int b=0;b<=t;b++){
            if(!dp[i][y][d][a][b]) continue;
            for(int ny=1;ny<=4;ny++){
                if(ny==y) continue;
                int nd = ny>y?1:0;
                int na=a, nb=b;
                if(d==1 && nd==0) na++;
                else if(d==0 && nd==1) nb++;
                if(na<=t && nb<=t) dp[i+1][ny][nd][na][nb]+=dp[i][y][d][a][b];
            }
        }
        long long ans=0;
        for(int y=1;y<=4;y++) for(int d=0;d<2;d++) ans += dp[n][y][d][t][t-1];
        printf("%lld\n",ans);
    }
    return 0;
}
