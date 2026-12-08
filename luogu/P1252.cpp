// P1252 马拉松接力赛：5 名选手，各跑 1..10 整数公里，共 25 km，最小化总时间。
// 直接枚举所有合法分配（每人 1..10、和为 25），记录最小时间与对应的安排。
#include <cstdio>
static int t[5][11];
static int cur[5], best[5];
static long long bestVal;
static void dfs(int i,int rem,long long val){
    if(val>=bestVal) return;
    if(i==5){
        if(rem==0){ bestVal=val; for(int k=0;k<5;k++) best[k]=cur[k]; }
        return;
    }
    int rest=5-i-1;                       // 后面还有多少人
    for(int d=1;d<=10;d++){
        int left=rem-d;
        if(left < rest*1 || left > rest*10) continue;   // 剩余人跑不完/超了
        cur[i]=d;
        dfs(i+1,left,val+t[i][d]);
    }
}
int main(){
    for(int i=0;i<5;i++) for(int k=1;k<=10;k++) scanf("%d",&t[i][k]);
    bestVal=(long long)4e18;
    dfs(0,25,0);
    printf("%lld\n", bestVal);
    for(int i=0;i<5;i++){ if(i) printf(" "); printf("%d", best[i]); }
    printf("\n");
    return 0;
}
