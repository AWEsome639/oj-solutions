#include <cstdio>
#include <cstdlib>
int main(){long long n,a,b,c,d;if(scanf("%lld %lld %lld %lld %lld",&n,&a,&b,&c,&d)!=5)return 0;
 bool ok;
 if(b+c==0){ok=!(a>0&&d>0);} else {ok=(llabs(b-c)<=1);}
 printf("%s\n",ok?"Yes":"No");return 0;}
