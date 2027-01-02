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
 int N;cin>>N; vector<ll> s(N),c(N),ss(N);
 for(int i=0;i<N;i++){cin>>s[i]>>c[i];ss[i]=s[i];}
 sort(ss.begin(),ss.end());
 ll ans=0;
 for(int i=0;i<N;i++){
  ll lo=lower_bound(ss.begin(),ss.end(),s[i])-ss.begin();
  ll hi=lower_bound(ss.begin(),ss.end(),c[i])-ss.begin();
  ll k=hi-lo; if(k<0)k=0; if(s[i]<c[i])k--;
  ans+=k;
 }
 cout<<ans<<"\n";return 0;}
