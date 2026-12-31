#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int main(){long long N;cin>>N;long long ans=0;for(long long u=1;u*u<=N;u++){long long hi=N/u;if(hi<u)continue;long long cnt=(hi-u)/2+1;ans=(ans+cnt%MOD)%MOD;}printf("%lld\n",ans%MOD);}
