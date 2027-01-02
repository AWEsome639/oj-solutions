#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> D(N);
    for(int i=0;i<N;i++) scanf("%lld",&D[i]);
    sort(D.begin(), D.end());
    const long long MOD=1000000007;
    vector<long long> dp2(N,0), pre2(N+1,0), dp3(N,0), pre3(N+1,0), dp4(N,0), pre4(N+1,0);
    for(int i=0;i<N;i++){
        int cnt = (int)(upper_bound(D.begin(), D.end(), D[i]/2) - D.begin());
        dp2[i] = cnt;
        pre2[i+1] = (pre2[i] + dp2[i]) % MOD;
    }
    for(int i=0;i<N;i++){
        int cnt = (int)(upper_bound(D.begin(), D.end(), D[i]/2) - D.begin());
        dp3[i] = pre2[cnt];
        pre3[i+1] = (pre3[i] + dp3[i]) % MOD;
    }
    long long ans=0;
    for(int i=0;i<N;i++){
        int cnt = (int)(upper_bound(D.begin(), D.end(), D[i]/2) - D.begin());
        dp4[i] = pre3[cnt];
        ans = (ans + dp4[i]) % MOD;
    }
    printf("%lld\n", ans%MOD);
    return 0;
}
