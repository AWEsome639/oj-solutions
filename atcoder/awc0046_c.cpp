#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<int>S(N);for(auto&x:S)cin>>x;
int dp[2][2];for(int a=0;a<2;a++)for(int b=0;b<2;b++)dp[a][b]=-1000000;
dp[0][0]=0;
for(int i=0;i<N;i++){
 int nd[2][2];for(int a=0;a<2;a++)for(int b=0;b<2;b++)nd[a][b]=-1000000;
 for(int a=0;a<2;a++)for(int b=0;b<2;b++){if(dp[a][b]<0&&dp[a][b]<-100)continue;
  for(int x=0;x<2;x++){
   if(S[i]==1&&x==0)continue;
   if(x==1&&a==1&&b==1)continue;
   int add=(x==1&&S[i]==0)?1:0;
   nd[b][x]=max(nd[b][x],dp[a][b]+add);}}
 for(int a=0;a<2;a++)for(int b=0;b<2;b++)dp[a][b]=nd[a][b];}
int ans=0;for(int a=0;a<2;a++)for(int b=0;b<2;b++)ans=max(ans,dp[a][b]);
cout<<ans<<"\n";return 0;}
