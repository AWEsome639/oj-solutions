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
 int N;cin>>N; vector<ll> c(N+1,0); ll z=0;
 for(int i=0;i<N;i++){int a;cin>>a; if(a==0)z++; else c[a]++;}
 ll ans=0; for(int x=1;x<=N;x++) if(c[x]>z)ans++;
 cout<<ans<<"\n";return 0;}
