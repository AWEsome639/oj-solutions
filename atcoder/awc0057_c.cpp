#include <bits/stdc++.h>
using namespace std;

const long long MOD=1000000007;
long long pw(long long a,long long e){long long r=1%MOD;a%=MOD;while(e>0){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;vector<long long>L(N);for(auto&x:L)cin>>x;
sort(L.begin(),L.end());long long S=0;for(auto&x:L)S=(S+x)%MOD;
long long ans=(L.back()%MOD)*pw(2,K)%MOD;
ans=(ans+(S-L.back()%MOD)+MOD)%MOD;
cout<<ans<<"\n";return 0;}
