#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,K;cin>>N>>K;long long ans=0;
for(int i=0;i<N;i++){long long a;cin>>a;ans+=a;}
ans+=(N-1)/K;cout<<ans<<"\n";return 0;}
