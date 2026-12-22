#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int h,w;scanf("%d %d",&h,&w);vector<vector<long long>> a(h,vector<long long>(w));for(int i=0;i<h;i++)for(int j=0;j<w;j++)scanf("%lld",&a[i][j]);
 vector<long long> dp=a[0],ndp(w);
 for(int i=1;i<h;i++){for(int j=0;j<w;j++){long long best=dp[j];if(j>0)best=max(best,dp[j-1]);if(j+1<w)best=max(best,dp[j+1]);ndp[j]=a[i][j]+best;}dp=ndp;}
 printf("%lld\n",*max_element(dp.begin(),dp.end()));}return 0;}
