#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
int main(){int N;scanf("%d",&N);
 vector<long long> fact(N+1),inv(N+1);
 fact[0]=1;for(int i=1;i<=N;i++)fact[i]=fact[i-1]*i%MOD;
 auto pw=[](long long b,long long e){long long r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;};
 inv[N]=pw(fact[N],MOD-2);for(int i=N;i>0;i--)inv[i-1]=inv[i]*i%MOD;
 auto C=[&](int n,int k)->long long{ if(k<0||k>n||n<0)return 0; return fact[n]*inv[k]%MOD*inv[n-k]%MOD; };
 for(int k=1;k<=N;k++){
   long long ans=0;
   int maxi=(k==1)?N:(N-1)/(k-1)+1;
   for(int i=1;i<=maxi;i++){
     int n=N-(i-1)*(k-1);
     if(n<i)break;
     ans=(ans+C(n,i))%MOD;
   }
   printf("%lld\n",ans);
 }
 return 0;}
