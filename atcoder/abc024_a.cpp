#include <cstdio>
int main(){long long A,B,C,K,S_,T;if(scanf("%lld %lld %lld %lld",&A,&B,&C,&K)!=4)return 0;if(scanf("%lld %lld",&S_,&T)!=2)return 0;
long long cost=S_*A+T*B;if(S_+T>=K)cost-=(S_+T)*C;printf("%lld\n",cost);return 0;}
