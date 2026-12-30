#include <cstdio>
int main(){long long A,B,N;if(scanf("%lld %lld %lld",&A,&B,&N)!=3)return 0;long long x=N<(B-1)?N:(B-1);printf("%lld\n",A*x/B);return 0;}
