#include <cstdio>
#include <cmath>
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){long long N;scanf("%lld",&N);long double x=sqrtl((long double)4.0L*(long double)N);unsigned long long s=(unsigned long long)x;while((__int128)s*s>(__int128)4*(__int128)N)s--;while((__int128)(s+1)*(s+1)<=(__int128)4*(__int128)N)s++;unsigned long long ce=(s*s==(unsigned long long)(4*(__int128)N))?s:s+1;printf("%llu\n",(unsigned long long)(2*N)-ce);}return 0;}
