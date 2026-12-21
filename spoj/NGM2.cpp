#include <bits/stdc++.h>
using namespace std;
int main(){ long long N; int K; scanf("%lld %d",&N,&K); vector<long long>a(K); for(int i=0;i<K;i++)scanf("%lld",&a[i]);
 long long bad=0;
 for(int mask=1; mask<(1<<K); mask++){ long long l=1; int bits=0; bool over=false;
   for(int i=0;i<K;i++) if(mask>>i&1){ bits++; long long g=__gcd(l,a[i]); l=l/g*a[i]; if(l>N){over=true;break;} }
   if(over) continue;
   long long cnt=N/l; if(bits&1) bad+=cnt; else bad-=cnt;
 }
 printf("%lld\n", N-bad); return 0; }
