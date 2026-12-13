#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long power(long long a,long long e){long long r=1;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    vector<int> s(n), p(n);
    for(int i=0;i<n;++i) cin>>s[i];
    for(int i=0;i<n;++i) cin>>p[i];
    long long P=0;
    for(int i=0;i<n;++i) P+=p[i];
    vector<array<long long,2>> dp(P+1);
    dp[0][0]=1;
    for(int i=0;i<n;++i){
        int w=p[i];
        for(int cur=P;cur>=w;--cur){
            if(s[i]==1){
                dp[cur][1]=(dp[cur][1]+dp[cur-w][0])%MOD;
                dp[cur][0]=(dp[cur][0]+dp[cur-w][1])%MOD;
            } else {
                dp[cur][1]=(dp[cur][1]+dp[cur-w][1])%MOD;
                dp[cur][0]=(dp[cur][0]+dp[cur-w][0])%MOD;
            }
        }
    }
    long long ans=0;
    for(long long w=1;w<=P;++w){
        if(dp[w][1]) ans=(ans+dp[w][1]*power(w,MOD-2))%MOD;
    }
    ans=ans*(P%MOD)%MOD;
    cout<<ans<<"\n";
    return 0;
}
// Time: O(n * sum p), Memory: O(sum p)
