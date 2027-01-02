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
 int N,M;cin>>N>>M; vector<ll> pre(N+1,0);
 for(int i=1;i<=N;i++){ll a;cin>>a;pre[i]=pre[i-1]+a;}
 for(int j=0;j<M;j++){int L,R;ll K;cin>>L>>R>>K;
  ll sum=pre[R]-pre[L-1];
  cout<<(sum>=K?"Dangerous":"Safe")<<"\n";}
 return 0;}
