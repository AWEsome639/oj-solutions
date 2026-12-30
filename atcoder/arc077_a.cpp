#include <cstdio>
long long a[200005];
int main(){
  int n; scanf("%d",&n);
  for(int i=0;i<n;i++) scanf("%lld",&a[i]);
  printf("%lld",a[n-1]);
  for(int i=n-3;i>=0;i-=2) printf(" %lld",a[i]);
  for(int i=(n%2?1:0);i<=n-2;i+=2) printf(" %lld",a[i]);
  printf("\n");
}
