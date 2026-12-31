#include <cstdio>
int g[505][505];
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  int c1=0;
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(((i+j)&1)==0) c1++;
  int a=1,b=c1+1;
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) g[i][j] = (((i+j)&1)==0)? a++ : b++;
  for(int i=0;i<N;i++){ for(int j=0;j<N;j++){ if(j) printf(" "); printf("%d",g[i][j]); } printf("\n"); }
  return 0;
}
