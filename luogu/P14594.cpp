#include <cstdio>
#include <cstring>
int main(){int n,m,k;if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
static bool mine[505][505];memset(mine,0,sizeof(mine));
for(int i=0;i<k;i++){int r,s;scanf("%d %d",&r,&s);mine[r][s]=true;}
static int cnt[505][505];memset(cnt,0,sizeof(cnt));
for(int r=1;r<=n;r++)for(int s=1;s<=m;s++)if(mine[r][s])
 for(int dr=-1;dr<=1;dr++)for(int ds=-1;ds<=1;ds++)if(dr||ds){int nr=r+dr,ns=s+ds;if(nr>=1&&nr<=n&&ns>=1&&ns<=m)cnt[nr][ns]++;}
for(int r=1;r<=n;r++){for(int s=1;s<=m;s++){if(s>1)putchar(' ');if(mine[r][s])putchar('B');else printf("%d",cnt[r][s]);}putchar('\n');}
return 0;}
