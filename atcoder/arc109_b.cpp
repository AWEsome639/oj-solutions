#include <cstdio>
#include <cmath>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;
long long k=(long long)((sqrt((long double)8*n+9)-1)/2);
while((__int128)(k+1)*(k+2)/2 <= (__int128)n+1) k++;
while(k>0 && (__int128)k*(k+1)/2 > (__int128)n+1) k--;
printf("%lld\n",n-k+1);return 0;}
