#include <cstdio>
int main(){
  long long X,Y,L,R,A,B; scanf("%lld %lld %lld %lld %lld %lld",&X,&Y,&L,&R,&A,&B);
  long long c=0;
  for(long long h=A;h<B;h++){ if(h>=L&&h<R) c+=X; else c+=Y; }
  printf("%lld\n",c);
  return 0;
}
