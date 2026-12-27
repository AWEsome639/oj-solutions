#include <stdio.h>
int d[105][105];
int main(){
  int t,n,i,j,k;
  if(scanf("%d",&t)!=1)return 0;
  while(t--){
    scanf("%d",&n);
    for(i=0;i<n;i++)for(j=0;j<n;j++)scanf("%d",&d[i][j]);
    for(k=0;k<n;k++)for(i=0;i<n;i++){
      if(d[i][k]==32765)continue;
      for(j=0;j<n;j++){
        if(d[k][j]==32765)continue;
        int s=d[i][k]+d[k][j];
        if(s<d[i][j])d[i][j]=s;
      }
    }
    for(i=0;i<n;i++){
      for(j=0;j<n;j++){if(j)printf(" ");printf("%d",d[i][j]);}
      printf("\n");
    }
  }
  return 0;
}
