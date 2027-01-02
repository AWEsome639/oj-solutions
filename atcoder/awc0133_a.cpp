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
 int N,M;ll K;cin>>N>>M>>K;
 vector<ll> T(N+1); for(int i=1;i<=N;i++)cin>>T[i];
 vector<char> dead(N+1,0);
 for(int j=0;j<M;j++){int d;cin>>d;dead[d]=1;}
 ll ans=0; for(int i=1;i<=N;i++) if(!dead[i]) ans+=T[i]/K;
 cout<<ans<<"\n";return 0;}
