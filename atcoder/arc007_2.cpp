#include <cstdio>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
int c[105]; c[0]=-1; for(int i=1;i<=n;i++) c[i]=i;
int player=0;
for(int i=0;i<m;i++){int d;if(scanf("%d",&d)!=1)break;
 int box=-1; for(int j=0;j<=n;j++) if(c[j]==d){ box=j; break; }
 if(box>=0){ c[box]=player; player=d; } }
for(int i=1;i<=n;i++) printf("%d\n",c[i]);
return 0;}
