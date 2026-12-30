#include <cstdio>
typedef long long ll;
int main(){ll n;scanf("%lld",&n);ll m=n;while(m%2==0)m/=2;ll cnt=0;for(ll d=1;d*d<=m;d++)if(m%d==0){cnt++;if(d*d!=m)cnt++;}printf("%lld\n",2*cnt);return 0;}
