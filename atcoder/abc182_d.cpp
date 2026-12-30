#include <cstdio>
typedef long long ll;
int main(){int n;scanf("%d",&n);ll cur=0,best=0,run=0,mx=0;for(int i=0;i<n;i++){ll a;scanf("%lld",&a);run+=a;if(run>mx)mx=run;ll cand=cur+mx;if(cand>best)best=cand;cur+=run;}printf("%lld\n",best);return 0;}
