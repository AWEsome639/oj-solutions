#include <cstdio>
#include <vector>
#include <algorithm>
int main(){long long n;int m;if(scanf("%lld %d",&n,&m)!=2)return 0;
std::vector<long long> a;for(int i=0;i<m;i++){long long x;if(scanf("%lld",&x)!=1)break;a.push_back(x);}
std::sort(a.begin(),a.end());
std::vector<long long> segs;long long prev=0;
for(size_t i=0;i<a.size();i++){if(a[i]-prev-1>0)segs.push_back(a[i]-prev-1);prev=a[i];}
if(n-prev>0)segs.push_back(n-prev);
if(segs.empty()){printf("0\n");return 0;}
long long k=*std::min_element(segs.begin(),segs.end());long long ans=0;
for(long long L:segs) ans+=(L+k-1)/k;
printf("%lld\n",ans);return 0;}
