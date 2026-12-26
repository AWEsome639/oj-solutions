#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll dp[35][35], ndp[35][35];
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    const int off=16;
    const int dx[6]={1,-1,0,0,1,-1};
    const int dy[6]={0,0,1,-1,-1,1};
    while(T--){
        int n; scanf("%d",&n);
        memset(dp,0,sizeof(dp));
        dp[off][off]=1;
        for(int step=0;step<n;step++){
            memset(ndp,0,sizeof(ndp));
            for(int x=0;x<35;x++)
                for(int y=0;y<35;y++) if(dp[x][y]){
                    for(int d=0;d<6;d++) ndp[x+dx[d]][y+dy[d]]+=dp[x][y];
                }
            memcpy(dp,ndp,sizeof(dp));
        }
        printf("%lld\n", dp[off][off]);
    }
    return 0;
}
