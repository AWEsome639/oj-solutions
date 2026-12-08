// P1594 护卫队：车辆不能超车，分成若干连续组；每组总重不超过桥承载，用时 = 桥长/组内最慢速度
// dp[i] = 前 i 辆车全部过桥的最短时间（分钟）；dp[i] = min_j (dp[j-1] + 60*L/minSpeed(j..i))
#include <bits/stdc++.h>
using namespace std;
int main(){ long long maxW, L; int n;
  if(scanf("%lld %lld %d",&maxW,&L,&n)!=3) return 0;
  vector<long long> w(n+1), s(n+1);
  for(int i=1;i<=n;i++) scanf("%lld %lld",&w[i],&s[i]);
  const double INF=1e18;
  vector<double> dp(n+1, INF); dp[0]=0;
  for(int i=1;i<=n;i++){
    long long sumW=0; long long minS=LLONG_MAX;
    for(int j=i;j>=1;j--){
      sumW += w[j];
      if(sumW > maxW) break;
      minS = min(minS, s[j]);
      double t = 60.0*(double)L/(double)minS;
      if(dp[j-1] + t < dp[i]) dp[i]=dp[j-1]+t;
    }
  }
  printf("%.1f\n", dp[n]);
  return 0; }
