#include <cstdio>
#include <algorithm>
int main(){int a[3];if(scanf("%d %d %d",&a[0],&a[1],&a[2])!=3)return 0;std::sort(a,a+3);printf("%d\n",a[1]);return 0;}
