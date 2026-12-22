#include <stdio.h>
int main(){int n;if(scanf("%d",&n)!=1)return 0;int pr[500],cnt=0;for(int x=999;x>=2;x--){int ok=1;for(int d=2;d*d<=x;d++)if(x%d==0){ok=0;break;}if(ok)pr[cnt++]=x;}int idx=0;for(int r=1;r<=n;r++){for(int j=0;j<r;j++){if(j)putchar(' ');printf("%d",pr[idx++]);}putchar('\n');}return 0;}
