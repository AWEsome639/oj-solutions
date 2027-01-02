#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long>X(N);for(auto&x:X)cin>>x;
sort(X.begin(),X.end());long long m=X[N/2];long long ans=0;
for(auto&x:X)ans+=llabs(x-m);
cout<<ans<<"\n";return 0;}
