#include <cstdio>
int f(long long x){int s=0;while(x){s+=(int)(x%10);x/=10;}return s;}
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;long long lo=N-200;if(lo<1)lo=1;
long long res[300];int k=0;
for(long long x=lo;x<=N;x++)if(x+f(x)==N)res[k++]=x;
printf("%d\n",k);for(int i=0;i<k;i++)printf("%lld\n",res[i]);return 0;}