#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<long long> b(n);
for(int i=0;i<n;i++){long long x;scanf("%lld",&x);b[i]=x-(i+1);}
std::nth_element(b.begin(),b.begin()+n/2,b.end());
long long med=b[n/2],ans=0;
for(int i=0;i<n;i++)ans+=std::abs(b[i]-med);
printf("%lld\n",ans);return 0;}
