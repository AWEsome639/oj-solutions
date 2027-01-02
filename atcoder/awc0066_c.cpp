#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,Q;cin>>N>>Q;vector<long long> W(N);for(auto&x:W)cin>>x;
vector<long long> d(N+1,0);
for(int j=0;j<Q;j++){int l,r;long long x;cin>>l>>r>>x;l--;d[l]+=x;d[r]-=x;}
long long cur=0,ans=0;
for(int i=0;i<N;i++){cur+=d[i];if(W[i]<=cur)ans++;}cout<<ans<<"\n";return 0;}
