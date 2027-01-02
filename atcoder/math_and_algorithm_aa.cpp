#include <cstdio>
#include <algorithm>
int main(){int n;scanf("%d",&n);static int a[200005];for(int i=0;i<n;i++)scanf("%d",&a[i]);std::sort(a,a+n);for(int i=0;i<n;i++)printf(i?" %d":"%d",a[i]);printf("\n");return 0;}
