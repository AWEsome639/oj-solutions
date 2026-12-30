#include <cstdio>
int main(){
  int n; long long X;
  scanf("%d %lld",&n,&X);
  long long a[64];
  for(int i=0;i<n;i++) scanf("%lld",&a[i]);
  long long sum=0;
  for(int i=0;i<n;i++) if((X>>i)&1) sum+=a[i];
  printf("%lld\n",sum);
}
