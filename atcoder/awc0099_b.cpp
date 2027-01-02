#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<pair<long long,long long>> bk(M);
 for(int i=0;i<M;i++){ long long s,r; cin>>s>>r; bk[i]={r,s}; }
 sort(bk.begin(),bk.end());
 vector<long long> rs(M), mx(M);
 long long cur=-1;
 for(int i=0;i<M;i++){ rs[i]=bk[i].first; if(bk[i].second>cur) cur=bk[i].second; mx[i]=cur; }
 long long ans=0;
 for(int j=0;j<N;j++){ long long t; cin>>t;
   int idx = (int)(upper_bound(rs.begin(),rs.end(),t)-rs.begin()) - 1;
   if(idx>=0) ans += mx[idx];
 }
 cout<<ans<<"\n"; return 0;}
