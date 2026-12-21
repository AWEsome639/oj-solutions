#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull; typedef __int128 i128;
long long isqrt(ull x){ ull r=sqrtl((long double)x); while((i128)(r+1)*(r+1)<=x) r++; while((i128)r*r>x) r--; return r; }
int main(){ ull N; scanf("%llu",&N); long long ans=0;
 for(int v=1; v<63; v++){ ull p=1ULL<<v; if(p>N) break; ull q=N/p; ull s=isqrt(q); ans += (long long)((s+1)/2); }
 printf("%lld\n",ans); return 0;}
