#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M,K;cin>>N>>M>>K;vector<long long>P(N);for(auto&x:P)cin>>x;
vector<long long>L(M);for(auto&x:L)cin>>x;
long long best=0;for(int i=0;i<K;i++){int t;cin>>t;best=max(best,L[t-1]);}
long long ans=0;for(auto&x:P)if(x<=best)ans+=x;
cout<<ans<<"\n";return 0;}
