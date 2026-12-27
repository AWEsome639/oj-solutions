#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    const long long MOD = 100000007LL;
    for(int tc=1;tc<=T;tc++){
        int N, M;
        scanf("%d %d",&N,&M);
        vector<int> A(N);
        for(int i=0;i<N;i++) scanf("%d",&A[i]);
        vector<char> bad(1024,0);
        for(int i=0;i<M;i++){
            int b; scanf("%d",&b);
            if(b<1024) bad[b]=1;
        }
        vector<long long> dp(1024,0), ndp(1024,0);
        dp[0]=1;
        for(int a: A){
            for(int x=0;x<1024;x++){
                long long v = dp[x] + dp[x^a];
                if(v>=MOD) v-=MOD;
                ndp[x]=v;
            }
            dp.swap(ndp);
        }
        long long ans=0;
        for(int x=0;x<1024;x++){
            if(!bad[x]){
                ans += dp[x];
                if(ans>=MOD) ans-=MOD;
            }
        }
        printf("Case %d: %lld\n", tc, ans);
    }
    return 0;
}
