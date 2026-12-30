#include <cstdio>
int main(){long long A,B,K,L;if(scanf("%lld %lld %lld %lld",&A,&B,&K,&L)!=4)return 0;long long best=K*A;long long cand[3]={K/L,K/L+1,0};for(int i=0;i<3;i++){long long t=cand[i];long long need=K-t*L;if(need<0)need=0;long long cost=t*B+need*A;if(cost<best)best=cost;}printf("%lld\n",best);return 0;}
