#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;cin>>N;long long s=0;int ans=0;
for(int i=1;i<=N;i++){long long a;cin>>a;s+=a;if(a*i>=s)ans++;}cout<<ans<<"\n";return 0;}
