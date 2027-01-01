#include <bits/stdc++.h>
using namespace std;
const int INF=1000000000;
int dp[45][405][405];
int main(){
    int N,Ma,Mb;
    if(scanf("%d %d %d",&N,&Ma,&Mb)!=3) return 0;
    vector<int> a(N),b(N),c(N);
    for(int i=0;i<N;i++) scanf("%d %d %d",&a[i],&b[i],&c[i]);
    for(int i=0;i<45;i++) for(int j=0;j<405;j++) for(int k=0;k<405;k++) dp[i][j][k]=INF;
    dp[0][0][0]=0;
    for(int i=0;i<N;i++){
        for(int x=0;x<=400;x++) for(int y=0;y<=400;y++){
            if(dp[i][x][y]==INF) continue;
            if(dp[i][x][y]<dp[i+1][x][y]) dp[i+1][x][y]=dp[i][x][y];
            int nx=x+a[i], ny=y+b[i];
            if(nx<=400&&ny<=400){
                int v=dp[i][x][y]+c[i];
                if(v<dp[i+1][nx][ny]) dp[i+1][nx][ny]=v;
            }
        }
    }
    int ans=INF;
    for(int x=1;x<=400;x++) for(int y=1;y<=400;y++){
        if(dp[N][x][y]==INF) continue;
        if((long long)y*Ma==(long long)x*Mb) ans=min(ans,dp[N][x][y]);
    }
    if(ans==INF) printf("-1\n"); else printf("%d\n",ans);
    return 0;
}
