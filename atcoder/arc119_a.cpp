#include <cstdio>
int main(){unsigned long long n;if(scanf("%llu",&n)!=1)return 0;unsigned long long best=~0ULL;
 for(int b=0;b<64;b++){unsigned long long a = b>=64?0:(n>>b); unsigned long long c = b>=64? n : (n & ((b==0)?0ULL:((1ULL<<b)-1))); unsigned long long cost=a+(unsigned long long)b+c; if(cost<best)best=cost;}
 printf("%llu\n",best);return 0;}
