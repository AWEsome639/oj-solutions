// P1510 精卫填海
// 0/1 背包：dp[j] = 用恰好 j 点体力能搬的最大体积（不可达为 -1）。
// 目标是找最小 j 使 dp[j] >= v，答案 = c - j；找不到输出 Impossible。
#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
    int v,n,c;
    if(scanf("%d %d %d",&v,&n,&c)!=3) return 0;
    static int dp[10005];
    for(int j=0;j<=c;j++) dp[j]=-1;
    dp[0]=0;
    for(int i=0;i<n;i++){
        int k,m;
        if(scanf("%d %d",&k,&m)!=2) return 0;
        if(m>c) continue;
        for(int j=c;j>=m;j--)
            if(dp[j-m]>=0){
                int nv=dp[j-m]+k;
                if(nv>dp[j]) dp[j]=nv;
            }
    }
    int bestCost=-1;
    for(int j=0;j<=c;j++){
        if(dp[j]>=v){ bestCost=j; break; }
    }
    if(bestCost<0) printf("Impossible\n");
    else printf("%d\n", c-bestCost);
    return 0;
}
