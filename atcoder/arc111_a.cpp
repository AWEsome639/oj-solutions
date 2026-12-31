#include <cstdio>
long long pw(long long b,long long e,long long m){long long r=1;b%=m;while(e){if(e&1)r=r*b%m;b=b*b%m;e>>=1;}return r;}
int main(){long long N,M;if(scanf("%lld %lld",&N,&M)!=2)return 0;
long long m2=M*M;long long r=pw(10,N,m2);long long q=r/M;printf("%lld\n",q%M);return 0;}