#include <bits/stdc++.h>
using namespace std;
static int dp[100005];
int main(){const int N=99999;vector<vector<int>> divs(N+1);for(int d=1;d<=N/2;d++)for(int m=d+d;m<=N;m+=d)divs[m].push_back(d);dp[1]=1;for(int m=2;m<=N;m++){int best=INT_MAX;for(int d:divs[m]){int v=1+dp[m-d];if(v<best)best=v;}dp[m]=best;}
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*8);char buf[16];while(T--){int n;scanf("%d",&n);int l=sprintf(buf,"%d\n",dp[n]);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
