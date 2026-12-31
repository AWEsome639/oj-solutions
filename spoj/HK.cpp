#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
static const int MOD = 1000000007;
int dp[1002], ndp[1002];
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n,m; scanf("%d %d",&n,&m);
        long long sumA=0;
        memset(dp,0,sizeof(dp)); dp[0]=1;
        int reach=0;
        for(int i=0;i<n;i++){
            long long a; scanf("%lld",&a);
            sumA+=a;
            vector<int> sh;
            for(int b=0;b<32;b++){
                long long v=a^((long long)1<<b);
                if(v<(long long)m+1) sh.push_back((int)v);
            }
            memset(ndp,0,sizeof(ndp));
            int nr=reach;
            for(int j=0;j<=reach;j++){
                if(!dp[j]) continue;
                int base=(int)((long long)dp[j]*32%MOD);
                int v=base;
                ndp[j]=(int)((ndp[j]+(long long)v)%MOD);
                for(size_t k=0;k<sh.size();k++){
                    int s=sh[k];
                    if(j+s>m) continue;
                    ndp[j+s]=(int)((ndp[j+s]+dp[j])%MOD);
                    if(j+s>nr) nr=j+s;
                }
            }
            memcpy(dp,ndp,sizeof(dp[0])*(size_t)(m+1));
            reach=nr;
        }
        long long numer=(30*sumA + (long long)n*4294967295LL)*15625LL;
        long long ip=numer/1000000LL, fp=numer%1000000LL;
        printf("%d %lld.%06lld\n", dp[m], ip, fp);
    }
    return 0;
}
