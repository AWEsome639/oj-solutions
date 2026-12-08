#include <cstdio>
#include <string>
#include <map>
#include <vector>
#include <queue>
#include <algorithm>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
std::map<std::string,int> id;std::vector<std::vector<std::pair<int,long long>>> g(n+1);
auto get=[&](const char*s){auto it=id.find(s);if(it!=id.end())return it->second;int k=id.size()+1;id[s]=k;return k;};
static char buf[32],buf2[32];
for(int i=0;i<m;i++){long long t;if(scanf("%s %s %lld",buf,buf2,&t)!=3)break;int a=get(buf),b=get(buf2);if((int)g.size()<=b)g.resize(b+1);g[a].push_back({b,t});}
int q;if(scanf("%d",&q)!=1)return 0;
while(q--){if(scanf("%s %s",buf,buf2)!=2)break;auto ia=id.find(buf),ib=id.find(buf2);
 if(ia==id.end()||ib==id.end()){printf("Roger\n");continue;}
 int s=ia->second,t=ib->second;int N=(int)id.size();
 std::vector<long long> d(N+1,1LL<<62);std::priority_queue<std::pair<long long,int>,std::vector<std::pair<long long,int>>,std::greater<>> pq;
 d[s]=0;pq.push({0,s});
 while(!pq.empty()){auto pr=pq.top();pq.pop();long long du=pr.first;int u=pr.second;if(du>d[u])continue;if(u==t)break;
  for(auto&e:g[u]){if(du+e.second<d[e.first]){d[e.first]=du+e.second;pq.push({d[e.first],e.first});}}}
 if(d[t]>=1LL<<62)printf("Roger\n");else printf("%lld\n",d[t]);}
return 0;}
