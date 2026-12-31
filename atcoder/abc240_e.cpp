#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<std::vector<int>> g(n+1);
std::vector<int> u(n),v(n);
for(int i=0;i<n-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
std::vector<int> parent(n+1,0),order;order.reserve(n);
std::vector<int> st;st.push_back(1);parent[1]=-1;
while(!st.empty()){int x=st.back();st.pop_back();order.push_back(x);
for(int y:g[x])if(y!=parent[x]){parent[y]=x;st.push_back(y);}}
std::vector<int> L(n+1,0),R(n+1,0);
int leaf=0;
for(int i=n-1;i>=0;i--){int x=order[i];
  bool isLeaf=true;int lo=1000000000,hi=-1;
  for(int y:g[x])if(y!=parent[x]){isLeaf=false;lo=std::min(lo,L[y]);hi=std::max(hi,R[y]);}
  if(isLeaf){L[x]=R[x]=++leaf;}
  else{L[x]=lo;R[x]=hi;}
}
for(int i=1;i<=n;i++)printf("%d %d\n",L[i],R[i]);
return 0;}
