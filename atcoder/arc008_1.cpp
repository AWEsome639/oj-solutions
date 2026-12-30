#include <cstdio>
#include <algorithm>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;
long long c1=n*15;long long c2=(n/10)*100+(n%10)*15;long long c3=((n+9)/10)*100;
printf("%lld\n",std::min(c1,std::min(c2,c3)));return 0;}
