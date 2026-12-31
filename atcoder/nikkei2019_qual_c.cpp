#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<std::pair<long long,long long>> v(N);
for(int i=0;i<N;i++)scanf("%lld %lld",&v[i].first,&v[i].second);
std::sort(v.begin(),v.end(),[](const std::pair<long long,long long>&a,const std::pair<long long,long long>&b){return a.first+a.second>b.first+b.second;});
long long ans=0;for(int i=0;i<N;i++){if(i%2==0)ans+=v[i].first;else ans-=v[i].second;}
printf("%lld\n",ans);return 0;}