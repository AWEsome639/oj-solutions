#include <cstdio>
int main(){int N;long long W;scanf("%d %lld",&N,&W);long long A[20],B[20];for(int i=0;i<N;i++)scanf("%lld %lld",&A[i],&B[i]);long long best=0;for(int mask=0;mask<(1<<N);mask++){long long sa=0,sb=0;for(int i=0;i<N;i++)if(mask>>i&1){sa+=A[i];sb+=B[i];}if(sb<=W&&sa>best)best=sa;}printf("%lld\n",best);return 0;}
