#include <cstdio>
int main(){
  int n,r;
  const long long MOD=10000007LL;
  static long long C[105][105];
  for(int i=0;i<=100;i++){ C[i][0]=1; for(int j=1;j<=i;j++) C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD; }
  while(scanf("%d %d",&n,&r)==2){
    if(r>n || r<1){ printf("-1\n"); continue; }
    printf("%lld\n", C[n-1][r-1]%MOD);
  }
  return 0;
}
