#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
long long S,T,K;cin>>S>>T>>K;
long long ans=-1;
if(T%S==0){long long v=T/S;long long k=0;while(v>1&&v%2==0){v/=2;k++;}if(v==1&&k<=K)ans=k;}
cout<<ans<<"\n";return 0;}
