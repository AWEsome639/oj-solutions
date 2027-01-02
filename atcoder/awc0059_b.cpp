#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M,K;cin>>N>>M>>K;vector<long long>T(M);for(auto&x:T)cin>>x;
vector<pair<long long,int>>q;
for(int i=0;i<N;i++){vector<long long>s(M);long long tot=0;bool ok=true;
 for(int j=0;j<M;j++){cin>>s[j];tot+=s[j];if(s[j]<T[j])ok=false;}
 if(ok)q.push_back({tot,i+1});}
if((int)q.size()<=K){for(auto&p:q)cout<<p.second<<"\n";return 0;}
sort(q.begin(),q.end(),greater<pair<long long,int>>());
long long B=q[K-1].first;vector<int>res;
for(auto&p:q)if(p.first>=B)res.push_back(p.second);
sort(res.begin(),res.end());
for(int x:res)cout<<x<<"\n";
return 0;}
