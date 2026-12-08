#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int main(){int n,m,k,r;scanf("%d %d %d %d",&n,&m,&k,&r);
 vector<int> t(n);for(int i=0;i<n;i++)scanf("%d",&t[i]);
 vector<int> wt(m),sc(m);for(int i=0;i<m;i++)scanf("%d",&wt[i]);for(int i=0;i<m;i++)scanf("%d",&sc[i]);
 // dp[s] = 得到至少 s 分所需的最少时间（s 上限 k）
 const int INF=1e9;vector<int> dp(k+1,INF);dp[0]=0;
 for(int i=0;i<m;i++){
  for(int s=k;s>=0;s--){if(dp[s]>=INF)continue;
   int ns=min(k,s+sc[i]);
   if(dp[s]+wt[i]<dp[ns])dp[ns]=dp[s]+wt[i];}}
 int need=dp[k];
 if(need>r){printf("0\n");return 0;}
 int rem=r-need;
 sort(t.begin(),t.end());
 int cnt=0;
 for(int i=0;i<n&&t[i]<=rem;i++){rem-=t[i];cnt++;}
 printf("%d\n",cnt);}
