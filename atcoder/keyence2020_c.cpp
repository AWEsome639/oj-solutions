#include <cstdio>
int main(){long long N,K,S;if(scanf("%lld %lld %lld",&N,&K,&S)!=3)return 0;long long pad=(S<1000000000LL)?1000000000LL:1LL;for(long long i=0;i<N;i++){if(i)printf(" ");if(i<K)printf("%lld",S);else printf("%lld",pad);}printf("\n");return 0;}
