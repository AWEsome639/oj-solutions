#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<long long>A(n+1,0),B(n+1,0),dp(n+1,0);
for(int i=2;i<=n;i++)scanf("%lld",&A[i]);
for(int i=3;i<=n;i++)scanf("%lld",&B[i]);
const long long INF=(1LL<<60);
for(int i=2;i<=n;i++)dp[i]=INF;
for(int i=1;i<=n;i++){
 if(i+1<=n)dp[i+1]=min(dp[i+1],dp[i]+A[i+1]);
 if(i+2<=n)dp[i+2]=min(dp[i+2],dp[i]+B[i+2]);}
vector<int> path;int cur=n;
while(cur>1){
 if(cur>=3&&dp[cur]==dp[cur-2]+B[cur]){path.push_back(cur);cur-=2;}
 else {path.push_back(cur);cur-=1;}}
path.push_back(1);reverse(path.begin(),path.end());
printf("%d\n",(int)path.size());
for(size_t i=0;i<path.size();i++){if(i)printf(" ");printf("%d",path[i]);}
printf("\n");}
