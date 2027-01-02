#include <bits/stdc++.h>
typedef long long ll;const ll MOD=1000000007LL;
int main(){int N;if(scanf("%d",&N)!=1)return 0;ll ans=0,p=1;
for(int i=0;i<N;i++){ll a;scanf("%lld",&a);ans=(ans+a%MOD*p)%MOD;p=p*2%MOD;}
printf("%lld\n",ans);return 0;}
