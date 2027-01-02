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
 int N,M;cin>>N>>M; vector<ll> p(N+1,0);
 for(int i=0;i<M;i++){int u,v;cin>>u>>v;p[u]+=v;p[v]+=u;}
 ll best=0; for(int i=1;i<=N;i++)best=max(best,p[i]);
 cout<<best<<"\n";return 0;}
