#include <cstdio>
#include <algorithm>
int main(){int n,m;scanf("%d %d",&n,&m);int a[128];
for(int i=0;i<n;i++)scanf("%d",&a[i]);
for(int i=0;i<m;i++){int x,y;scanf("%d %d",&x,&y);
for(int j=0;j<n;j++)if(a[j]==x){a[j]=y;break;}}
std::sort(a,a+n);
for(int i=0;i<n;i++){if(i)putchar(' ');printf("%d",a[i]);}
putchar('\n');return 0;}
