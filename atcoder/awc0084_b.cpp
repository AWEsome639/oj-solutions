#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> T(N);
 for(int i=0;i<N;i++) cin>>T[i];
 unordered_map<long long,long long> mp;
 mp.reserve(M*2+10);
 for(int j=0;j<M;j++){ long long s,c; cin>>s>>c; auto it=mp.find(s); if(it==mp.end()||c<it->second) mp[s]=c; }
 long long ans=0;
 for(int i=0;i<N;i++){ auto it=mp.find(T[i]); if(it==mp.end()){ cout<<-1<<"\n"; return 0; } ans+=it->second; }
 cout<<ans<<"\n"; return 0;}
