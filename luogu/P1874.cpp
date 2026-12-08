// P1874 快速求和
// 把字符串切分成若干段（可为前导零），使各段数值之和等于 n，最小化 '+' 的个数（=段数-1）。
// DP：dp[i][v] = 用前 i 个字符凑出和 v 所需的最少加号数。枚举最后一段 s[j..i-1]。
// 段值随长度单调不减（数字非负），一旦 > n 即可停止向左延伸。
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
static const int INF=1e9;
static int dp[42][100005];
int main(){
    static char s[64];
    if(scanf("%s",s)!=1) return 0;
    int n; if(scanf("%d",&n)!=1) return 0;
    int L=strlen(s);
    for(int i=0;i<=L;i++) for(int v=0;v<=n;v++) dp[i][v]=INF;
    dp[0][0]=0;
    for(int i=1;i<=L;i++){
        long long num=0, pw=1;
        for(int j=i-1;j>=0;j--){                 // 最后一段 = s[j..i-1]
            num += (long long)(s[j]-'0')*pw;
            pw*=10;
            if(num>n) break;
            if(dp[j][0]==INF && i==L) { /* 仅剪枝占位，不影响 */ }
            int add = (j==0)? 0 : 1;             // j>0 表示前面已有部分，插入一个 '+'
            int* prev=dp[j]; int* cur=dp[i];
            for(int v=0;v+ (int)num<=n;v++){
                if(prev[v]+add < cur[v+(int)num]) cur[v+(int)num]=prev[v]+add;
            }
        }
    }
    printf("%d\n", dp[L][n]>=INF? -1 : dp[L][n]);
    return 0;
}
