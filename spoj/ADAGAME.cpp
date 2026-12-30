#include <cstdio>
static int TA[101][10000];
static int TV[101][10000];
static int nxtv[4][10000];
int main(){
  for(int v=0; v<10000; v++){
    TA[0][v]=v-1; TV[0][v]=v-1;
    int p=1;
    for(int k=0;k<4;k++){
      int d=(v/p)%10;
      nxtv[k][v] = (d==9)? (v-9*p) : (v+p);
      p*=10;
    }
  }
  for(int r=1;r<=100;r++){
    for(int v=0;v<10000;v++){
      int mx=-2, mn=1000000000;
      for(int k=0;k<4;k++){
        int c=TV[r-1][nxtv[k][v]];
        if(c>mx) mx=c;
        int d=TA[r-1][nxtv[k][v]];
        if(d<mn) mn=d;
      }
      TA[r][v]=mx; TV[r][v]=mn;
    }
  }
  int T; if(scanf("%d",&T)!=1) return 0;
  char buf[16];
  while(T--){
    scanf("%s", buf);
    int M; scanf("%d",&M);
    int N = (buf[0]-'0')*1000 + (buf[1]-'0')*100 + (buf[2]-'0')*10 + (buf[3]-'0');
    if(N <= TA[M][N]) printf("Ada\n"); else printf("Vinit\n");
  }
  return 0;
}
