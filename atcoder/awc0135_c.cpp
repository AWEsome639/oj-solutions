#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <cmath>
using namespace std;
typedef long long ll;

int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M;cin>>N>>M;
 vector<vector<ll>> A(N,vector<ll>(M));
 for(int i=0;i<N;i++)for(int j=0;j<M;j++)cin>>A[i][j];
 vector<vector<ll>> dp(N,vector<ll>(M,0));
 for(int i=0;i<N;i++)for(int j=0;j<M;j++){
  ll best=-1;
  if(i>0)best=max(best,dp[i-1][j]);
  if(j>0)best=max(best,dp[i][j-1]);
  if(best<0)best=0;
  dp[i][j]=best+A[i][j];
 }
 cout<<dp[N-1][M-1]<<"\n";return 0;}
