#include <cstdio>
int main(){
  long long A,B,C,D; scanf("%lld %lld %lld %lld",&A,&B,&C,&D);
  long long l=B*C, r=D*A;
  if(l>r) printf("TAKAHASHI\n");
  else if(l<r) printf("AOKI\n");
  else printf("DRAW\n");
  return 0;
}
