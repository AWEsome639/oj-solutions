#include <cstdio>
#include <algorithm>
int main(){long long a,b,c;scanf("%lld %lld %lld",&a,&b,&c);long long mx=std::max(a,std::max(b,c));long long s=a+b+c;if((3*mx-s)%2!=0)mx++;printf("%lld\n",(3*mx-s)/2);return 0;}
