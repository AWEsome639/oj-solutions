#include <cstdio>
int main(){long long N,K;scanf("%lld %lld",&N,&K);long long L=K-1,G=N-K;long long cnt=1+3*L+3*G+6*L*G;printf("%.20f\n",(double)cnt/(double)(N*N*N));return 0;}
