#include <cstdio>
int main(){
  char g[5][6];
  for(int i=0;i<5;i++) scanf("%s",g[i]);
  int best=100;
  for(int r=0;r<5;r++){int c=0;for(int j=0;j<5;j++)if(g[r][j]!='o')c++;if(c<best)best=c;}
  for(int col=0;col<5;col++){int c=0;for(int i=0;i<5;i++)if(g[i][col]!='o')c++;if(c<best)best=c;}
  {int c=0;for(int i=0;i<5;i++)if(g[i][i]!='o')c++;if(c<best)best=c;}
  {int c=0;for(int i=0;i<5;i++)if(g[i][4-i]!='o')c++;if(c<best)best=c;}
  printf("%d\n",best);
  return 0;
}
