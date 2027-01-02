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
 int N;cin>>N; vector<ll> A(N); for(int i=0;i<N;i++)cin>>A[i];
 ll ans=A[0];
 for(int i=1;i<N;i++){ if(A[i]>A[i-1])ans+=2*A[i]; else ans+=A[i]; }
 cout<<ans<<"\n";return 0;}
