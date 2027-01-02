#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;ll M;int K;scanf("%d %lld %d",&n,&M,&K);
vector<int> T;vector<ll> v;
for(int i=0;i<n;i++){ll c,p;int t;scanf("%lld %d %lld",&c,&t,&p);if(p>c){T.push_back(t);v.push_back(p-c);}}
vector<ll> dp(K+1,0);
int cnt=T.size();
for(int t=1;t<=K;t++){
dp[t]=dp[t-1];
for(int i=0;i<cnt;i++)if(T[i]<=t){ll cand=dp[t-T[i]]+v[i];if(cand>dp[t])dp[t]=cand;}
}
printf("%lld\n",dp[K]*M);return 0;}
