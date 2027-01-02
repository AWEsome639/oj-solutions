#include <bits/stdc++.h>
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;long long n=N/1000,best=(long long)1e18;
for(long long t=n/10;t>=0&&t>=n/10-6;t--){long long rem=n-10*t;long long c=t+rem/5+rem%5;if(c<best)best=c;}
printf("%lld\n",best);return 0;}
