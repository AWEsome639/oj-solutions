#include <cstdio>
#include <algorithm>
#include <vector>
int main(){
  int n; if(scanf("%d",&n)!=1) return 0;
  std::vector<long long> a(n), b(n), v;
  for(int i=0;i<n;i++) scanf("%lld",&a[i]);
  for(int i=0;i<n;i++) scanf("%lld",&b[i]);
  std::vector<long long> sb=b; std::sort(sb.begin(), sb.end());
  for(int j=0;j<n;j++){
    long long x = a[0]^b[j];
    std::vector<long long> t(n);
    for(int i=0;i<n;i++) t[i]=a[i]^x;
    std::sort(t.begin(), t.end());
    if(t==sb) v.push_back(x);
  }
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  printf("%d\n",(int)v.size());
  for(size_t i=0;i<v.size();i++) printf("%lld\n", v[i]);
  return 0;
}
