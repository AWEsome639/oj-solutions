#include <cstdio>
#include <algorithm>
int main(){long long a,b,c,d;if(scanf("%lld %lld %lld %lld",&a,&b,&c,&d)!=4) return 0;
 long long lo=std::max(a,c),hi=std::min(b,d);
 printf(lo<=hi?"Yes\n":"No\n");}
