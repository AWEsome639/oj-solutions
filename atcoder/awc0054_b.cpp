#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long W;cin>>N>>W;vector<pair<long long,long long>>v(N);
for(int i=0;i<N;i++){long long l,w;cin>>l>>w;v[i]={l,l+w};}
sort(v.begin(),v.end());
long long ans=0,cl=-1,cr=-1;
for(auto&p:v){long long l=p.first,r=p.second;
 if(l>cr){if(cr>=0)ans+=cr-cl;cl=l;cr=r;}
 else if(r>cr)cr=r;}
if(cr>=0)ans+=cr-cl;
cout<<ans<<"\n";return 0;}
