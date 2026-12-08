#include <cstdio>
int main(){int n,m,k;if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
static int bx[205],br[205],bt[205];for(int i=0;i<k;i++)scanf("%d %d %d",&bx[i],&br[i],&bt[i]);
int arrived=0;
for(int j=1;j<=m;j++){bool killed=false;
 for(int i=0;i<k&&!killed;i++){int pos=bt[i]-j+1;if(pos<1||pos>n)continue;int d=bx[i]-pos;if(d<0)d=-d;if(d<=br[i])killed=true;}
 if(!killed)arrived++;}
printf("%d\n",arrived);return 0;}
