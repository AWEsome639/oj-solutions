#include <cstdio>
#include <string>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
const int MAXN=105, MAXS=2605;
int dp[MAXN][MAXS];
int main(){
    // dp[len][sum]：长度 len、各字符 a..z（0..25）之和为 sum 的方案数
    dp[0][0]=1;
    for(int len=1;len<MAXN;len++){
        // 前缀和优化
        vector<ll> pre(MAXS,0);
        for(int s=0;s<MAXS;s++){
            pre[s]=(s? pre[s-1]:0)+dp[len-1][s];
            pre[s]%=MOD;
        }
        for(int s=0;s<MAXS;s++){
            int lo=s-25;
            ll v=pre[s]-(lo-1>=0? pre[lo-1]:0);
            dp[len][s]=(int)((v%MOD+MOD)%MOD);
        }
    }
    int T; if(scanf("%d",&T)!=1)return 0;
    char buf[256];
    while(T--){
        if(scanf("%s",buf)!=1) return 0;
        string s=buf;
        int n=s.size(), sum=0;
        for(char c:s) sum += c-'a';
        ll ans=(dp[n][sum]-1+MOD)%MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
