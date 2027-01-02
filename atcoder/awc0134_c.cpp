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
 int N;ll D;cin>>N>>D;
 vector<pair<ll,ll>> a(N);
 for(int i=0;i<N;i++){cin>>a[i].first>>a[i].second;}
 sort(a.begin(),a.end());
 const ll INF=1LL<<62;
 vector<ll> full(N,INF);
 deque<int> dq; int l=0; ll ans=INF;
 for(int i=0;i<N;i++){
  while(l<i && a[i].first-a[l].first>D){ if(!dq.empty()&&dq.front()==l)dq.pop_front(); l++; }
  if(!dq.empty()) ans=min(ans, a[i].second+full[dq.front()]);
  ll best = a[i].second;
  if(!dq.empty()) best = min(best, a[i].second+full[dq.front()]);
  full[i]=best;
  while(!dq.empty()&&full[dq.back()]>=full[i])dq.pop_back();
  dq.push_back(i);
 }
 if(ans>=INF)cout<<-1<<"\n"; else cout<<ans<<"\n";
 return 0;}
