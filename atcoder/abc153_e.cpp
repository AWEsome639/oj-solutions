#include <cstdio>
#include <vector>
int main(){ int H,N; if(scanf("%d %d",&H,&N)!=2) return 0;
 std::vector<int> A(N),B(N);
 for(int i=0;i<N;i++) scanf("%d %d",&A[i],&B[i]);
 const long long INF=1LL<<60;
 std::vector<long long> dp(H+1, INF); dp[0]=0;
 for(int h=1;h<=H;h++){ for(int i=0;i<N;i++){ int from=h-A[i]; if(from<0) from=0; if(dp[from]+B[i]<dp[h]) dp[h]=dp[from]+B[i]; } }
 printf("%lld\n",dp[H]); return 0;}
