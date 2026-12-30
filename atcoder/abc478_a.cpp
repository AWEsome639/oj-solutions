#include <cstdio>
int main(){int n,m;scanf("%d %d",&n,&m);for(int i=0;i<n;i++)printf("%d\n",m/n+(i<m%n));return 0;}
