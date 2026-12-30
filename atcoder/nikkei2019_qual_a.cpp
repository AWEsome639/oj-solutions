#include <cstdio>
#include <algorithm>
int main(){int n,a,b;if(scanf("%d %d %d",&n,&a,&b)!=3) return 0;
 printf("%d %d\n",std::min(a,b),std::max(0,a+b-n));}
