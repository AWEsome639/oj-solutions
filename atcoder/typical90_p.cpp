#include <bits/stdc++.h>
using namespace std;
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
 long long c[3];scanf("%lld %lld %lld",&c[0],&c[1],&c[2]);
 sort(c,c+3);
 long long x=c[0],y=c[1],z=c[2];
 long long best=LLONG_MAX;
 for(long long i=0;i<=9999&&i*x<=N;i++){
   long long rem=N-i*x;
   for(long long j=0;j+i<=9999&&j*y<=rem;j++){
     long long left=rem-j*y;
     if(left%z==0){long long k=left/z;if(i+j+k<=9999&&i+j+k<best)best=i+j+k;}
   }
 }
 printf("%lld\n",best);return 0;}
