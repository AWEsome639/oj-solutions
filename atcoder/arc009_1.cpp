#include <cstdio>
int main(){
  int N; scanf("%d",&N);
  long long total=0;
  for(int i=0;i<N;i++){ long long a,b; scanf("%lld %lld",&a,&b); total+=a*b; }
  printf("%lld\n",total*105/100);
  return 0;
}
