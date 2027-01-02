#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,S;
if(!(cin>>N>>S)) return 0;
const int INF=1e9;
vector<int> dp(S+1, INF);
dp[0]=0;
for(int i=0;i<N;i++){
  int a; cin>>a;
  for(int s=S;s>=a;s--){
    if(dp[s-a]+1<dp[s]) dp[s]=dp[s-a]+1;
  }
}
cout<<(dp[S]>=INF?-1:dp[S])<<'\n';
return 0;}
