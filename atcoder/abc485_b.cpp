#include <cstdio>
int main(){
  int N,M; scanf("%d %d",&N,&M);
  char s[105][105];
  for(int i=0;i<N;i++) scanf("%s",s[i]);
  for(int i=0;i<N;i++){
    bool all=true; for(int j=0;j<M;j++) if(s[i][j]!='x'){all=false;break;}
    if(all){ printf("Faucet %d\n",i+1); return 0; }
  }
  for(int j=0;j<M;j++){
    bool all=true; for(int i=0;i<N;i++) if(s[i][j]!='x'){all=false;break;}
    if(all){ printf("Drain %d\n",j+1); return 0; }
  }
  return 0;
}
