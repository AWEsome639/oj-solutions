#include <bits/stdc++.h>
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<ll> x(N),y(N);
for(int i=0;i<N;i++)scanf("%lld %lld",&x[i],&y[i]);
ll ans=0;
for(int t=0;t<2;t++){std::vector<ll>&v=t?y:x;std::sort(v.begin(),v.end());
 ll pre=0;for(int i=0;i<N;i++){ans+=v[i]*(ll)i-pre;pre+=v[i];}}
printf("%lld\n",ans);return 0;}
