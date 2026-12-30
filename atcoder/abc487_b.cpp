#include <cstdio>
int main(){
  long long A,B; scanf("%lld %lld",&A,&B);
  long long d=2*A-B;
  if(d<=0){ printf("-1\n"); return 0; }
  long long p=1;
  for(int i=1;i<=200;i++){
    if(A <= d*p){ printf("%d\n",i); return 0; }
    if(p> (long long)4e18/d) { printf("%d\n",i); return 0; }
    p*=2;
  }
  printf("-1\n");
  return 0;
}
