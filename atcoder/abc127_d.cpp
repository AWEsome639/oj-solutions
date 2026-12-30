#include <cstdio>
#include <algorithm>
#include <vector>
int main(){int n,m;scanf("%d %d",&n,&m);static long long a[100005];for(int i=0;i<n;i++)scanf("%lld",a+i);std::vector<std::pair<long long,long long>> ops(m);for(int i=0;i<m;i++)scanf("%lld %lld",&ops[i].first,&ops[i].second);std::sort(a,a+n);std::sort(ops.begin(),ops.end(),[](const std::pair<long long,long long>&x,const std::pair<long long,long long>&y){return x.second>y.second;});long long ans=0;int li=0;for(int i=0;i<m&&li<n;i++){long long b=ops[i].first,c=ops[i].second;while(b>0&&li<n&&a[li]<c){ans+=c;li++;b--;}}while(li<n){ans+=a[li];li++;}printf("%lld\n",ans);return 0;}
