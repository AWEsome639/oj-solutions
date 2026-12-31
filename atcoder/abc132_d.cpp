#include <cstdio>
#include <vector>
const long long MOD=1000000007;
long long modpow(long long b,long long e){long long r=1;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;
std::vector<long long> f(N+2,1),inv(N+2,1);
for(int i=1;i<=N+1;i++)f[i]=f[i-1]*i%MOD;
inv[N+1]=modpow(f[N+1],MOD-2);
for(int i=N+1;i>=1;i--)inv[i-1]=inv[i]*i%MOD;
auto C=[&](int n,int r)->long long{if(r<0||r>n||n<0)return 0;return f[n]*inv[r]%MOD*inv[n-r]%MOD;};
for(int i=1;i<=K;i++)printf("%lld\n",C(K-1,i-1)*C(N-K+1,i)%MOD);return 0;}