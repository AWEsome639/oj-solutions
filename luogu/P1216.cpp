// P1216 [IOI1994/USACO1.5] 数字三角形
// 自底向上 DP：dp[j] = a[i][j] + max(dp[j], dp[j+1])，最后 dp[0] 即最大路径和。
#include <cstdio>
int main(){
    int r;
    if(scanf("%d",&r)!=1) return 0;
    static long long a[1005][1005];
    for(int i=0;i<r;i++) for(int j=0;j<=i;j++) scanf("%lld",&a[i][j]);
    for(int i=r-2;i>=0;i--)
        for(int j=0;j<=i;j++)
            a[i][j] += (a[i+1][j] > a[i+1][j+1]) ? a[i+1][j] : a[i+1][j+1];
    printf("%lld\n", a[0][0]);
    return 0;
}
