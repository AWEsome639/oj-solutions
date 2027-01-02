#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 long long N; int M,Q; if(!(cin>>N>>M>>Q)) return 0;
 vector<long long> B(M);
 for(int i=0;i<M;i++) cin>>B[i];
 vector<pair<long long,long long>> ev; ev.reserve(2*Q);
 for(int i=0;i<Q;i++){ long long l,r; cin>>l>>r; ev.push_back({l,1}); ev.push_back({r+1,-1}); }
 sort(ev.begin(),ev.end());
 vector<long long> pos(ev.size()), pre(ev.size());
 long long cur=0;
 for(size_t i=0;i<ev.size();i++){ cur+=ev[i].second; pos[i]=ev[i].first; pre[i]=cur; }
 long long ans=0;
 for(int i=0;i<M;i++){
   // count events with pos <= B[i]
   long long val=0;
   long long idx = (long long)(upper_bound(pos.begin(),pos.end(),B[i])-pos.begin());
   if(idx>0) val = pre[idx-1];
   if(val%2!=0) ans++;
 }
 cout<<ans<<"\n"; return 0;}
