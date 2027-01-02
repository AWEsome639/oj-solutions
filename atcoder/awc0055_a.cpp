#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,K;cin>>N>>K;vector<long long>D(N);for(auto&x:D)cin>>x;
long long ans=0;
for(int p=0;p<N;p+=K+1)for(int i=p;i<min(p+K,N);i++)ans+=D[i];
cout<<ans<<"\n";return 0;}
