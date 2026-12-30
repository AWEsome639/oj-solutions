#include <cstdio>
int main(){long long N,M,K;scanf("%lld %lld %lld",&N,&M,&K);for(long long i=0;i<=N;i++)for(long long j=0;j<=M;j++){if(i*(M-j)+(N-i)*j==K){printf("Yes\n");return 0;}}printf("No\n");return 0;}
