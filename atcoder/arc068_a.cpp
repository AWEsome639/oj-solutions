#include <cstdio>
int main(){long long x;if(scanf("%lld",&x)!=1)return 0;if(x<=6){printf("1\n");return 0;}
long long q=x/11,r=x%11;long long ans=2*q;if(r>0)ans+=(r<=6?1:2);printf("%lld\n",ans);return 0;}
