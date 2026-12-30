#include <cstdio>
int main(){
  long long H,W; scanf("%lld %lld",&H,&W);
  if(W*10000 >= 25*H*H) printf("Yes\n"); else printf("No\n");
  return 0;
}
