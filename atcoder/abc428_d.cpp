#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll isqrt(ll x){ if(x<0) return 0; ll r=(ll)sqrtl((long double)x); while((__int128)(r+1)*(r+1)<=x) r++; while((__int128)r*r>x) r--; return r; }
int main(){int T;if(scanf("%d",&T)!=1)return 0;ll p10[13];p10[0]=1;for(int i=1;i<=12;i++)p10[i]=p10[i-1]*10;
 while(T--){ll C,D;scanf("%lld %lld",&C,&D);ll lo=C+1,hi=C+D;ll ans=0;
  for(int d=1;d<=10;d++){ if(p10[d-1]>hi) break; ll lowN=max(lo,p10[d-1]); ll highN=min(hi,p10[d]-1); if(lowN>highN) continue;
    ll L=C*p10[d]+lowN, R=C*p10[d]+highN; ans += isqrt(R)-isqrt(L-1);
  }
  printf("%lld\n",ans);
 } return 0;}
