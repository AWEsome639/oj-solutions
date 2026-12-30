#include <cstdio>
int main(){
  long long N; scanf("%lld",&N);
  long long idx=N-1;
  int d1 = idx/100000 + 1; idx%=100000;
  int d3 = idx/10000; idx%=10000;
  int d4 = idx/1000; idx%=1000;
  int d5 = idx/100; idx%=100;
  int d7 = idx/10;
  int d8 = idx%10;
  printf("%d%d%d%d%d%d%d%d%d\n",d1,d1,d3,d4,d5,d5,d7,d8,d7);
  return 0;
}
