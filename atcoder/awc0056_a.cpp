#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<long long>A(N);for(auto&x:A)cin>>x;
long long ans=0;
for(int j=0;j<M;j++){int b;long long s;cin>>b>>s;ans+=A[b-1]+s;}
cout<<ans<<"\n";return 0;}
