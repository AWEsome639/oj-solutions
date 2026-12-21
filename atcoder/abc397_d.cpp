#include <bits/stdc++.h>
using namespace std;
int main(){ long long N; scanf("%lld",&N);
 for(long long d=1; (__int128)d*d*d<=N; d++){
   if(N%d) continue;
   long long q = N/d;
   __int128 D = (__int128)12*q - (__int128)3*d*d;
   if(D<0) continue;
   long long s = (long long)sqrtl((long double)D);
   for(long long t=s-2; t<=s+2; t++){
     if(t<0) continue;
     if((__int128)t*t != D) continue;
     long long num = -3*d + t;
     if(num<=0 || num%6) continue;
     long long y = num/6;
     if(y<=0) continue;
     long long x = d + y;
     if((__int128)x*x*x - (__int128)y*y*y == N){ printf("%lld %lld\n", x, y); return 0; }
   }
 }
 printf("-1\n"); return 0; }
