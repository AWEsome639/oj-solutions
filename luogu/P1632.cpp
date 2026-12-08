#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstdlib>
int main(){int n;if(scanf("%d",&n)!=1)return 0;static long long X[55],Y[55];for(int i=0;i<n;i++)scanf("%lld %lld",&X[i],&Y[i]);
std::vector<long long> xs(X,X+n),ys(Y,Y+n);
std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());
std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
for(int k=1;k<=n;k++){long long best=-1;
 for(long long cx:xs)for(long long cy:ys){std::vector<long long> d;d.reserve(n);
  for(int i=0;i<n;i++)d.push_back(llabs(X[i]-cx)+llabs(Y[i]-cy));
  std::sort(d.begin(),d.end());long long s=0;for(int t=0;t<k;t++)s+=d[t];
  if(best<0||s<best)best=s;}
 printf("%lld\n",best);}
return 0;}
