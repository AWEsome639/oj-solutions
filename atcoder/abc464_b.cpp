#include <cstdio>
int main(){
  int H,W; scanf("%d %d",&H,&W);
  char g[55][55];
  for(int i=0;i<H;i++) scanf("%s",g[i]);
  int t=0,b=H-1,l=0,r=W-1;
  while(t<=b){ bool all=true; for(int j=l;j<=r;j++) if(g[t][j]=='#'){all=false;break;} if(all)t++;else break; }
  while(t<=b){ bool all=true; for(int j=l;j<=r;j++) if(g[b][j]=='#'){all=false;break;} if(all)b--;else break; }
  while(l<=r){ bool all=true; for(int i=t;i<=b;i++) if(g[i][l]=='#'){all=false;break;} if(all)l++;else break; }
  while(l<=r){ bool all=true; for(int i=t;i<=b;i++) if(g[i][r]=='#'){all=false;break;} if(all)r--;else break; }
  for(int i=t;i<=b;i++){ for(int j=l;j<=r;j++) putchar(g[i][j]); putchar('\n'); }
  return 0;
}
