#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;scanf("%d %d",&n,&m);string S;cin>>S;
 const int INF=1e9;vector<int>dp(n+1,INF);dp[n]=0;
 deque<int>dq;
 for(int i=n-1;i>=0;i--){
  int j=i+1;if(j<=n){while(!dq.empty()&&dp[dq.back()]>=dp[j])dq.pop_back();dq.push_back(j);}
  while(!dq.empty()&&dq.front()>i+m)dq.pop_front();
  if(S[i]=='1'){dp[i]=INF;}
  else if(!dq.empty()&&dp[dq.front()]<INF)dp[i]=dp[dq.front()]+1;
 }
 if(dp[0]>=INF){printf("-1\n");return 0;}
 vector<int>ans;int pos=0;
 while(pos<n){int pick=-1;
  for(int d=1;d<=m&&pos+d<=n;d++)if(S[pos+d]=='0'&&dp[pos+d]==dp[pos]-1){pick=d;break;}
  if(pick<0)break;ans.push_back(pick);pos+=pick;}
 for(size_t i=0;i<ans.size();i++)printf("%d%c",ans[i],i+1==ans.size()?'\n':' ');
 return 0;}
