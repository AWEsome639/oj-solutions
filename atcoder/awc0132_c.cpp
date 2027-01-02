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
 int N,Q;cin>>N>>Q;
 vector<ll> P(N+1),D(N+1),pmn(N+1);
 ll pref=0,cur=1LL<<62;
 for(int i=1;i<=N;i++){cin>>P[i]>>D[i];
  ll b=P[i]-pref; if(b<cur)cur=b; pmn[i]=cur; pref+=D[i];}
 for(int j=0;j<Q;j++){ll S;cin>>S;
  int lo=1,hi=N,ans=N;
  while(lo<=hi){int mid=(lo+hi)/2;
   if(pmn[mid]<S){ans=mid;hi=mid-1;}else lo=mid+1;}
  if(pmn[N]>=S)cout<<N<<"\n"; else cout<<(ans-1)<<"\n";}
 return 0;}
