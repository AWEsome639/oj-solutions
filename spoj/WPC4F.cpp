#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        long long dp[3]={0,0,0};
        for(int i=0;i<n;i++){
            long long c[3]; scanf("%lld %lld %lld",&c[0],&c[1],&c[2]);
            if(i==0){ dp[0]=c[0]; dp[1]=c[1]; dp[2]=c[2]; }
            else{
                long long nd[3];
                for(int s=0;s<3;s++){
                    long long best=LLONG_MAX;
                    for(int t=0;t<3;t++) if(t!=s) best=min(best,dp[t]);
                    nd[s]=best+c[s];
                }
                for(int s=0;s<3;s++) dp[s]=nd[s];
            }
        }
        printf("%lld\n", min(dp[0],min(dp[1],dp[2])));
    }
    return 0;
}
