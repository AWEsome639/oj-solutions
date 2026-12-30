#include <cstdio>
int main(){long long N,K;scanf("%lld %lld",&N,&K);
 long long c0=N/K,c1=0;
 if(K%2==0){long long h=K/2;if(h<=N)c1=(N-h)/K+1;}
 long long ans=c0*c0*c0+c1*c1*c1;
 printf("%lld\n",ans);return 0;}
