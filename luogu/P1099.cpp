// 树网的核：先求直径，再在直径上取长度<=s 的连续段，最小化偏心距
// 偏心距 = max(段端点到直径两端的距离, 段上各点的“最远非直径分支”高度)
#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;
struct Ed{int to,w;};
static vector<Ed> g[305];
static int n,s;
static long long dist[305];static int par[305];
static void dfs(int u,int p,long long d){
 dist[u]=d;par[u]=p;
 for(size_t i=0;i<g[u].size();i++){int v=g[u][i].to;if(v==p)continue;dfs(v,u,d+g[u][i].w);}
}
int main(){if(scanf("%d %d",&n,&s)!=2)return 0;
 for(int i=0;i<n-1;i++){int u,v,w;scanf("%d %d %d",&u,&v,&w);g[u].push_back({v,w});g[v].push_back({u,w});}
 // 找直径一端
 dfs(1,0,0);int A=1;for(int i=1;i<=n;i++)if(dist[i]>dist[A])A=i;
 dfs(A,0,0);int B=1;for(int i=1;i<=n;i++)if(dist[i]>dist[B])B=i;
 // 直径路径 A->B
 vector<int> path;for(int v=B;v!=0;v=par[v]){path.push_back(v);if(v==A)break;}
 reverse(path.begin(),path.end());
 int L=(int)path.size();
 // 直径上每个点的位置
 static long long pos[305];static bool onPath[305];
 memset(onPath,0,sizeof(onPath));
 for(int i=0;i<L;i++){onPath[path[i]]=true;pos[path[i]]=dist[path[i]];/* dist 从 A 起算 */}
 // 每个直径点的最远非直径分支高度
 static long long h[305];
 for(int i=0;i<L;i++){
   int u=path[i];long long best=0;
   for(size_t k=0;k<g[u].size();k++){int v=g[u][k].to;if(onPath[v])continue;
     // 以 v 为根子树内最远距离
     static long long d2[305];static int q[305];int qh=0,qt=0;
     // BFS 求 v 子树（父为 u）最远点距离
     vector<pair<int,int> > st;st.push_back({v,u});long long mx=0;
     static long long dd[305];static int pv[305];
     int head=0;vector<pair<int,int> > vec;vec.push_back({v,u});
     dd[v]=g[u][k].w;pv[v]=u;
     // 用栈做迭代 DFS
     static int stackv[305],stackp[305];int top=0;stackv[top]=v;stackp[top]=u;top++;
     static long long curd[305];curd[v]=g[u][k].w;
     while(top>0){top--;int x=stackv[top],pp=stackp[top];long long cd=curd[x];if(cd>mx)mx=cd;
       for(size_t t=0;t<g[x].size();t++){int y=g[x][t].to;if(y==pp)continue;curd[y]=cd+g[x][t].w;stackv[top]=y;stackp[top]=x;top++;}}
     if(mx>best)best=mx;
   }
   h[i]=best;
 }
 long long ans=1LL<<60;
 for(int i=0;i<L;i++)for(int j=i;j<L;j++){
   if(pos[path[j]]-pos[path[i]]>s)break;
   long long e1=pos[path[i]];               // 到 A 的距离
   long long e2=dist[B]-pos[path[j]];       // 到 B 的距离
   long long e=max(e1,e2);
   for(int k=i;k<=j;k++)e=max(e,h[k]);
   if(e<ans)ans=e;
 }
 printf("%lld\n",ans);return 0;}
