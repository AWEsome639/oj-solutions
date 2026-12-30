#include <cstdio>
int main(){unsigned long long S;scanf("%llu",&S);
 unsigned long long B=1000000000ULL;
 unsigned long long y=(S+B-1)/B;unsigned long long x=B*y-S;
 printf("0 0 %llu 1 %llu %llu\n",B,x,y);return 0;}
