#include <cstdio>
#include <vector>
#include <algorithm>
#include <functional>
int main(){int n,q;if(scanf("%d %d",&n,&q)!=2)return 0;
std::vector<long long> x(n+1);for(int i=1;i<=n;i++)scanf("%lld",&x[i]);
std::vector<std::vector<int>> g(n+1);
for(int i=0;i<n-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
std::vector<int> parent(n+1,0),order;order.reserve(n);
std::vector<int> st;st.push_back(1);parent[1]=-1;
while(!st.empty()){int c=st.back();st.pop_back();order.push_back(c);
for(int y:g[c])if(y!=parent[c]){parent[y]=c;st.push_back(y);}}
std::vector<std::vector<long long>> best(n+1);
for(int i=n-1;i>=0;i--){int c=order[i];
  std::vector<long long>& b=best[c];b.push_back(x[c]);
  for(int y:g[c])if(y!=parent[c]){for(long long z:best[y])b.push_back(z);}
  std::sort(b.begin(),b.end(),std::greater<long long>());
  if(b.size()>20)b.resize(20);
}
for(int i=0;i<q;i++){int vv,kk;scanf("%d %d",&vv,&kk);printf("%lld\n",best[vv][kk-1]);}
return 0;}
