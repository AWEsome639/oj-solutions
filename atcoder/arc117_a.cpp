#include <cstdio>
int main(){
  long long A,B; scanf("%lld %lld",&A,&B);
  long long S=A*(A+1)/2, T=B*(B+1)/2;
  if(S==T){
    for(long long i=1;i<=A;i++) printf("%lld ",i);
    for(long long i=1;i<=B;i++) printf("%lld ", -i);
    printf("\n");
  } else if(S>T){
    for(long long i=1;i<=A;i++) printf("%lld ",i);
    for(long long i=1;i<B;i++) printf("%lld ",-i);
    printf("%lld\n",-(B+(S-T)));
  } else {
    for(long long i=1;i<A;i++) printf("%lld ",i);
    printf("%lld ",A+(T-S));
    for(long long i=1;i<=B;i++) printf("%lld ",-i);
    printf("\n");
  }
  return 0;
}
