#include <cstdio>
int main(){int n,m;scanf("%d %d",&n,&m);int best[128];for(int i=1;i<=m;i++)best[i]=-1;
for(int i=0;i<n;i++){int c,s;scanf("%d %d",&c,&s);if(s>best[c])best[c]=s;}
for(int i=1;i<=m;i++)printf("%d%c",best[i],i==m?'\n':' ');return 0;}
