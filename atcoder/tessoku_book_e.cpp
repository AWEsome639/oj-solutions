#include <bits/stdc++.h>
using namespace std;
int main(){long long n,k;cin>>n>>k;long long ans=0;
for(long long a=1;a<=n;a++){long long lo=max(1LL,k-a-n),hi=min(n,k-a-1);if(hi>=lo)ans+=hi-lo+1;}
cout<<ans<<"\n";}
