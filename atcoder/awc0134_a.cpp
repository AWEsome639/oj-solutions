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
 int N;cin>>N; vector<vector<ll>> g(N+1);
 for(int i=0;i<N;i++){int c;ll l;cin>>c>>l;g[c].push_back(l);}
 ll ans=0;
 for(int c=1;c<=N;c++){ if(g[c].size()<2)continue; sort(g[c].begin(),g[c].end());
  ll pref=0; for(size_t j=0;j<g[c].size();j++){ ans+=g[c][j]*(ll)j-pref; pref+=g[c][j]; } }
 cout<<ans<<"\n";return 0;}
