#include <cstdio>
int main(){long long k,N;if(scanf("%lld %lld",&k,&N)!=2)return 0;
unsigned long long nn=(unsigned long long)N;unsigned long long p=1,ans=0;
while(nn){if(nn&1ULL)ans+=(unsigned long long)p;nn>>=1;if(nn)p*=k;}
printf("%llu\n",ans);return 0;}
