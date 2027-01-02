#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<pair<long long,long long>>ev;
for(int i=0;i<N;i++){long long X,L,R,C;cin>>X>>L>>R>>C;ev.push_back({X-L,C});ev.push_back({X+R+1,-C});}
sort(ev.begin(),ev.end());
long long cur=0,ans=0;
for(size_t i=0;i<ev.size();){
 long long p=ev[i].first;
 while(i<ev.size()&&ev[i].first==p){cur+=ev[i].second;i++;}
 ans=max(ans,cur);}
cout<<ans<<"\n";return 0;}
