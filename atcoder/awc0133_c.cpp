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
 int N,K;cin>>N>>K; vector<int> P(N+1,0),sz(N+1,1);
 for(int i=2;i<=N;i++)cin>>P[i];
 for(int i=N;i>=2;i--) sz[P[i]]+=sz[i];
 cout<<(N-sz[K])<<"\n";return 0;}
