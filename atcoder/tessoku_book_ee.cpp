#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  int N; long long L,R;
  if(scanf("%d %lld %lld",&N,&L,&R)!=3) return 0;
  vector<ll> X(N+1);
  for(int i=1;i<=N;i++) scanf("%lld",&X[i]);
  const int INF=1000000000;
  vector<int> dp(N+1,INF);
  dp[1]=0;
  deque<int> dq;
  int add=1;
  for(int i=2;i<=N;i++){
    while(add<i && X[add]<=X[i]-L){
      if(dp[add]<INF){
        while(!dq.empty() && dp[dq.back()]>=dp[add]) dq.pop_back();
        dq.push_back(add);
      }
      add++;
    }
    while(!dq.empty() && X[dq.front()]<X[i]-R) dq.pop_front();
    if(!dq.empty()) dp[i]=dp[dq.front()]+1;
  }
  printf("%d\n",dp[N]);
  return 0;
}
