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
 int N,K,T;cin>>N>>K>>T; vector<ll> A(N+1),o;
 for(int i=1;i<=N;i++){cin>>A[i]; if(i!=T)o.push_back(A[i]);}
 ll ans=A[T];
 sort(o.rbegin(),o.rend());
 for(int i=0;i<K-1;i++)ans+=o[i];
 cout<<ans<<"\n";return 0;}
