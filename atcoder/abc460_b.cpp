#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 i128;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){ll x1,y1,r1,x2,y2,r2;scanf("%lld %lld %lld %lld %lld %lld",&x1,&y1,&r1,&x2,&y2,&r2);
  i128 dx=(i128)x1-x2,dy=(i128)y1-y2; i128 d2=dx*dx+dy*dy; i128 s=(i128)r1+r2; i128 d=(i128)r1-r2; if(d<0)d=-d; i128 lo=d*d, hi=s*s;
  puts(d2>=lo&&d2<=hi?"Yes":"No");}return 0;}
