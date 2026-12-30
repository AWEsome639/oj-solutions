#include <cstdio>
int main(){int n;scanf("%d",&n);int f[105]={0};for(int i=0;i<n;i++){int a;scanf("%d",&a);f[a]++;}
int s=0;for(int v=0;v<=100;v++)if(f[v]%2)s+=v;printf("%d\n",s);return 0;}
