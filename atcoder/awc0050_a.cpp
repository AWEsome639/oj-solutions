#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long>A(N),B(N);for(auto&x:A)cin>>x;for(auto&x:B)cin>>x;
long long ans=0;for(int i=0;i<N;i++)ans+=llabs(A[i]-B[i]);
cout<<ans<<"\n";return 0;}
