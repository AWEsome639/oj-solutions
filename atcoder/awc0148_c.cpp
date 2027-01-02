#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,T,S;scanf("%d %d %d",&n,&T,&S);int cap=T-S;
vector<int> c(n);vector<ll> p(n);
for(int i=0;i<n;i++)scanf("%d %lld",&c[i],&p[i]);
vector<ll> dp(cap+1,0);
for(int i=0;i<n;i++)for(int t=cap;t>=c[i];t--){ll cand=dp[t-c[i]]+p[i];if(cand>dp[t])dp[t]=cand;}
ll best=0;for(int t=0;t<=cap;t++)best=max(best,dp[t]);
printf("%lld\n",best);return 0;}
