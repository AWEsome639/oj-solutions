#include <cstdio>
#include <algorithm>
int main(){int a,b;scanf("%d %d",&a,&b);int d=a>b?a-b:b-a;printf("%d\n",std::min(d,10-d));return 0;}
