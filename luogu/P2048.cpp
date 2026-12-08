#include <cstdio>
#include <cmath>
#include <cstring>
int main(){long long w;char c;scanf("%lld %c",&w,&c);long long fee=8;if(w>1000){long long over=w-1000;fee+=4*((over+499)/500);}if(c=='y')fee+=5;printf("%lld\n",fee);}
