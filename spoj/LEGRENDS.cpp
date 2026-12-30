#include <cstdio>
static long long pw(long long b,long long e,long long m){long long r=1%m;b%=m;while(e){if(e&1)r=r*b%m;b=b*b%m;e>>=1;}return r;}
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){long long a,p;if(scanf("%lld %lld",&a,&p)!=2)break;a%=p;if(a==0){puts("0");continue;}long long r=pw(a,(p-1)/2,p);puts(r==1?"1":"-1");}return 0;}
