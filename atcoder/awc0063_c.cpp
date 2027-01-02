#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long pw(long long b,long long e){long long r=1;b%=MOD;while(e>0){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;vector<long long> S(N);for(auto&x:S)cin>>x;
int mi=0;for(int i=1;i<N;i++)if(S[i]>S[mi])mi=i;
long long ans=S[mi]%MOD*pw(2,K)%MOD;
for(int i=0;i<N;i++)if(i!=mi)ans=(ans+S[i]%MOD)%MOD;
cout<<ans<<"\n";return 0;}
