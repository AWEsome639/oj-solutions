#include<cstdio>
long long f[1000001],M=1000000007;
long long pw(long long b,long long e){long long r=1;for(;e;e>>=1,b=b*b%M)if(e&1)r=r*b%M;return r;}
int main(){int T,n,i;scanf("%d",&T);f[1]=1;for(i=2;i<=1000000;i++)f[i]=(f[i-1]+f[i-2])%1000000006;while(T--){scanf("%d",&n);printf("%lld\n",n?pw(2,f[n]):1);}return 0;}
