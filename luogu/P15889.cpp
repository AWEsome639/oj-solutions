#include <cstdio>
// 留 k 给自己(0<=k<=N)，剩 N-k 分给两儿子 d 天，每天每人 x 欧元 => 2*d*x=N-k
// 方案数 = sum_{m=1}^{floor(N/2)} d(m) + 1（加 N=k,d=0 的情况）
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
 long long ans=1; // k=N, d=0
 long long lim=N/2;
 for(long long x=1;x<=lim;x++)
   for(long long m=x;m<=lim;m+=x) ans++;
 printf("%lld\n",ans);return 0;}
