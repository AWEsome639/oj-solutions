#include <cstdio>
#include <algorithm>
int main(){
  long long v[3]; scanf("%lld %lld %lld",&v[0],&v[1],&v[2]);
  std::sort(v,v+3);
  long long sum=v[0]+v[1]+v[2];
  if(2*v[2]>sum){ printf("-1\n"); return 0; }
  printf("%lld\n",v[2]);
  return 0;
}
