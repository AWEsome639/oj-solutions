#include <bits/stdc++.h>
using namespace std;
const int MAXN=100005;
vector<int> adj[MAXN];
int depth[MAXN], up[18][MAXN];
int LOGN;
vector<int> seg[400005];
int ansQ[100005];
int Q;
void addInterval(int node,int l,int r,int ql,int qr,int v){
 if(ql<=l&&r<=qr){seg[node].push_back(v);return;}
 int mid=(l+r)>>1;
 if(ql<=mid)addInterval(node<<1,l,mid,ql,qr,v);
 if(qr>mid)addInterval(node<<1|1,mid+1,r,ql,qr,v);
}
int lca(int u,int v){
 if(depth[u]<depth[v])swap(u,v);
 int diff=depth[u]-depth[v];
 for(int k=0;k<LOGN;k++)if(diff>>k&1)u=up[k][u];
 if(u==v)return u;
 for(int k=LOGN-1;k>=0;k--)if(up[k][u]!=up[k][v]){u=up[k][u];v=up[k][v];}
 return up[0][u];
}
int dist(int u,int v){int w=lca(u,v);return depth[u]+depth[v]-2*depth[w];}
void dfsSeg(int node,int l,int r,int a,int b,int dlen){
 // save & apply
 int sa=a,sb=b,sd=dlen;
 for(size_t i=0;i<seg[node].size();i++){int v=seg[node][i];
   if(a==-1){a=b=v;dlen=0;continue;}
   int da=dist(v,a),db=dist(v,b);
   if(da>dlen&&da>=db){b=v;dlen=da;}
   else if(db>dlen){a=v;dlen=db;}
 }
 if(l==r){ansQ[l]=dlen;}
 else{int mid=(l+r)>>1;dfsSeg(node<<1,l,mid,a,b,dlen);dfsSeg(node<<1|1,mid+1,r,a,b,dlen);}
 a=sa;b=sb;dlen=sd;
}
int main(){int N;if(scanf("%d",&N)!=1)return 0;for(int i=0;i<N-1;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);adj[v].push_back(u);}
 LOGN=1;while((1<<LOGN)<=N)LOGN++;
 // BFS order
 vector<int> order;order.reserve(N);order.push_back(1);up[0][1]=0;depth[1]=0;
 vector<int> par(N+1,0);
 for(size_t h=0;h<order.size();h++){int u=order[h];for(size_t k=0;k<adj[u].size();k++){int v=adj[u][k];if(v==par[u])continue;par[v]=u;up[0][v]=u;depth[v]=depth[u]+1;order.push_back(v);}}
 for(int k=1;k<LOGN;k++)for(int v=1;v<=N;v++)up[k][v]=up[k-1][up[k-1][v]];
 scanf("%d",&Q);vector<vector<int>> tog(N+1);
 for(int t=1;t<=Q;t++){int x;scanf("%d",&x);tog[x].push_back(t);}
 for(int v=1;v<=N;v++){
   bool black=true;int start=1;
   for(size_t k=0;k<tog[v].size();k++){int t=tog[v][k];
     if(black){if(start<=t-1)addInterval(1,1,Q,start,t-1,v);black=false;}
     else{start=t;black=true;}
   }
   if(black&&start<=Q)addInterval(1,1,Q,start,Q,v);
 }
 dfsSeg(1,1,Q,-1,-1,0);
 string out;out.reserve((size_t)Q*8);for(int t=1;t<=Q;t++){out+=to_string(ansQ[t]);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
