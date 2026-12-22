#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;unordered_map<ll,int> dp;dp.reserve((size_t)N*2+10);int ans=0;
 for(int i=0;i<N;i++){ll a;scanf("%lld",&a);int v=1;auto it=dp.find(a-1);if(it!=dp.end())v=max(v,it->second+1);auto jt=dp.find(a);if(jt==dp.end())dp[a]=v;else if(v>jt->second)jt->second=v;else v=jt->second;if(v>ans)ans=v;}
 printf("%d\n",ans);return 0;}
