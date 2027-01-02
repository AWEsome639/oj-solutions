#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
using namespace std;
static const long long MOD=1000000007LL;
static char s[1005], t[105][1005];
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    scanf("%s",s);
    int lens[105];
    for(int i=0;i<N;i++){ scanf("%s",t[i]); lens[i]=(int)strlen(t[i]); }
    int n=(int)strlen(s);
    vector<long long> dp(n+1,0); dp[0]=1;
    for(int i=1;i<=n;i++){
        long long v=0;
        for(int k=0;k<N;k++){
            int L=lens[k];
            if(L>i) continue;
            if(memcmp(s+i-L,t[k],L)==0) v+=dp[i-L];
        }
        dp[i]=v%MOD;
    }
    printf("%lld\n", dp[n]%MOD);
    return 0;
}
