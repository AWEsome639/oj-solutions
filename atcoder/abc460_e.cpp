#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 i128;
const ll MOD=998244353;
ll gcdll(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;
 while(T--){ll N,M;scanf("%lld %lld",&N,&M);
  ll ans=0;ll pw=1; // 10^{d-1}
  ll pwmod=1%M; // 10^{d-1} mod M
  for(int d=1;d<=19;d++){
   if(pw>N)break;
   i128 hi128=(i128)pw*10-1;ll hi=(hi128<N)?(ll)hi128:N;
   ll c=hi-pw+1;
   ll r=pwmod*10%M; // 10^d mod M
   ll t=(r-1+M)%M;
   ll g=gcdll(M,t);ll mp=M/g;ll a=N/mp;
   ans=(ans+(c%MOD)*(a%MOD))%MOD;
   if(d<19){pw*=10;pwmod=pwmod*10%M;}
  }
  out+=to_string(ans);out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
