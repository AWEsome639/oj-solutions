#include <bits/stdc++.h>
using namespace std;

const long long MOD=1000000007LL;
long long pw(long long b,long long e){long long r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 vector<long long> A(N); for(int i=0;i<N;i++) cin>>A[i];
 long long cur=1;
 for(int i=0;i<K;i++) cur=cur*(A[i]%MOD)%MOD;
 long long ans=cur;
 for(int i=K;i<N;i++){
   cur=cur*pw(A[i-K]%MOD,MOD-2)%MOD;
   cur=cur*(A[i]%MOD)%MOD;
   ans=(ans+cur)%MOD;
 }
 cout<<ans%MOD<<"\n"; return 0;}
