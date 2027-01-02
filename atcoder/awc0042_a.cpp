#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;long long ans=0;
for(int i=0;i<N;i++){long long a,b;cin>>a>>b;long long t=a+b;if(t>0)ans+=(t+K-1)/K;}
cout<<ans<<"\n";return 0;}
