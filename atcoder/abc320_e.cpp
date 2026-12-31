#include <cstdio>
#include <vector>
#include <set>
#include <queue>
#include <functional>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
std::set<int> avail;for(int i=1;i<=n;i++)avail.insert(i);
std::priority_queue<std::pair<long long,int>,std::vector<std::pair<long long,int>>,std::greater<std::pair<long long,int>>> ret;
std::vector<long long> got(n+1,0);
for(int i=0;i<m;i++){
  long long t,w,s;scanf("%lld %lld %lld",&t,&w,&s);
  while(!ret.empty()&&ret.top().first<=t){avail.insert(ret.top().second);ret.pop();}
  if(avail.empty())continue;
  int p=*avail.begin();avail.erase(avail.begin());
  got[p]+=w;
  ret.push({t+s,p});
}
for(int i=1;i<=n;i++)printf("%lld\n",got[i]);return 0;}
