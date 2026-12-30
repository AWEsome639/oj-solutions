#include <cstdio>
int main(){
  long long H1,W1,H2,W2; scanf("%lld %lld %lld %lld",&H1,&W1,&H2,&W2);
  if(H1==H2||H1==W2||W1==H2||W1==W2) printf("YES\n"); else printf("NO\n");
  return 0;
}
