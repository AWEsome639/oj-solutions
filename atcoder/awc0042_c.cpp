#include <bits/stdc++.h>
using namespace std;

const long long MOD=998244353;
long long pw(long long a,long long e){long long r=1%MOD;a%=MOD;while(e>0){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,D;cin>>N>>D;vector<long long>P(N);long long prod=1;for(auto&x:P){cin>>x;prod=prod%MOD*(x%MOD)%MOD;}
long long W=0;for(int j=0;j<D;j++){long long w;cin>>w;W=(W+w)%MOD;}
if(W==0){cout<<0<<"\n";return 0;}
long long S=0;for(auto&x:P)S=(S+x%MOD)%MOD;
long long ans=prod*pw(W,N)%MOD*pw(pw(S,N),MOD-2)%MOD;
cout<<ans<<"\n";return 0;}
