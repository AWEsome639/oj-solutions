#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long X;cin>>N>>X;long long ans=0;
for(int i=0;i<N;i++){long long a;cin>>a;if(a>X)ans+=a-X;}
cout<<ans<<"\n";return 0;}
