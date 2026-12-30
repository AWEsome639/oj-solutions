#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    const int MAXS=100000;
    static long long dp[MAXS+1];
    int coins[5]={2,3,6,7,8};
    dp[0]=1;
    for(int ci=0;ci<5;ci++){
        int c=coins[ci];
        for(int s=c;s<=MAXS;s++) dp[s]+=dp[s-c];
    }
    for(int i=0;i<n;i++){
        int s;
        if(scanf("%d",&s)!=1) break;
        if(s<0) s=0;
        printf("%lld\n",dp[s]);
    }
    return 0;
}
