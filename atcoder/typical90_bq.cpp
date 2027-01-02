#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long pw(long long b,long long e){long long r=1%MOD;b%=MOD;while(e>0){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){long long N,K;if(scanf("%lld %lld",&N,&K)!=2)return 0;
 long long ans;
 if(K<3){
  if(N==1)ans=K%MOD;
  else if(N==2)ans=(K%MOD)*((K-1)%MOD)%MOD;
  else ans=0;
 }else{
  if(N==1)ans=K%MOD;
  else if(N==2)ans=(K%MOD)*((K-1)%MOD)%MOD;
  else ans=(K%MOD)*((K-1)%MOD)%MOD*pw(K-2,N-2)%MOD;
 }
 printf("%lld\n",(ans+MOD)%MOD);return 0;}
