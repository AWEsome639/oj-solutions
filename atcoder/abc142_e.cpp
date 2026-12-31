#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<pair<int,long long>> boxes;
    for(int i=0;i<m;i++){
        long long a; int b; scanf("%lld %d",&a,&b);
        int mask=0;
        for(int j=0;j<b;j++){int c;scanf("%d",&c); mask|=1<<(c-1);}
        boxes.push_back({mask,a});
    }
    int full=1<<n;
    const long long INF=1LL<<60;
    vector<long long> dp(full,INF); dp[0]=0;
    for(int mask=0;mask<full;mask++){
        if(dp[mask]>=INF) continue;
        for(auto &bx: boxes){
            int nm=mask|bx.first;
            if(dp[nm]>dp[mask]+bx.second) dp[nm]=dp[mask]+bx.second;
        }
    }
    printf("%lld\n", dp[full-1]>=INF? -1 : dp[full-1]);
    return 0;
}
