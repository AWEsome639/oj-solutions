#include <cstdio>
int main(){long long s=0;for(int i=0;i<3;i++){long long a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;s+=a*b/10;}printf("%lld\n",s);return 0;}
