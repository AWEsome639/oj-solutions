#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstdlib>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<long long> a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
std::sort(a.begin(),a.end());
long long best=0;
for(int t=0;t<2;t++){
  std::vector<int> o;int lo=0,hi=n-1;
  for(int k=0;k<n;k++){
    if((k%2==0)==(t==0)){o.push_back(hi--);}else{o.push_back(lo++);}
  }
  long long s1=0;for(int i=0;i+1<n;i++)s1+=std::abs(a[o[i]]-a[o[i+1]]);
  if(s1>best)best=s1;
  int last=o[n-1];o.pop_back();o.insert(o.begin(),last);
  long long s2=0;for(int i=0;i+1<n;i++)s2+=std::abs(a[o[i]]-a[o[i+1]]);
  if(s2>best)best=s2;
}
printf("%lld\n",best);return 0;}
