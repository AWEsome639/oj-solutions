#include <cstdio>
#include <algorithm>
int main(){int n;scanf("%d",&n);static std::pair<long long,long long> seg[100005];for(int i=0;i<n;i++){long long x,l;scanf("%lld %lld",&x,&l);seg[i]=std::make_pair(x+l,x-l);}std::sort(seg,seg+n);long long last=-(long long)4e18;int cnt=0;for(int i=0;i<n;i++){if(seg[i].second>=last){cnt++;last=seg[i].first;}}printf("%d\n",cnt);return 0;}
