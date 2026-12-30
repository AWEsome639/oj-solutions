#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long s=0,v;for(int i=0;i<n;i++){if(scanf("%lld",&v)!=1)return 0;if(v<80)s+=80-v;}printf("%lld\n",s);return 0;}
