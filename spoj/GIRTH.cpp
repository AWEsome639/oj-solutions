#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;int tc=0;while(T--){tc++;int N,M;if(scanf("%d %d",&N,&M)!=2)break;vector<vector<int>> adj(N+1);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);adj[a].push_back(b);adj[b].push_back(a);}
 int best=1e9,bu=-1,bv=-1;vector<int> par(N+1),dist(N+1),bp(N+1),bd(N+1);
 for(int s=1;s<=N;s++){
   fill(dist.begin(),dist.end(),-1);fill(par.begin(),par.end(),0);
   queue<int> q;dist[s]=0;q.push(s);
   while(!q.empty()){int u=q.front();q.pop();for(int v:adj[u]){if(dist[v]==-1){dist[v]=dist[u]+1;par[v]=u;q.push(v);}else if(v!=par[u]){int cand=dist[u]+dist[v]+1;if(cand<best){best=cand;bu=u;bv=v;bp=par;bd=dist;}}}}
 }
 if(best>=100000000){printf("Case #%d: -1\n",tc);continue;}
 // find LCA of bu,bv in tree bp
 int u=bu,v=bv;while(bd[u]>bd[v])u=bp[u];while(bd[v]>bd[u])v=bp[v];while(u!=v){u=bp[u];v=bp[v];}int w=u;
 vector<int> pu;{int x=bu;while(true){pu.push_back(x);if(x==w)break;x=bp[x];}}
 vector<int> pv;{int x=bv;while(x!=w){pv.push_back(x);x=bp[x];}}
 vector<int> cyc=pu;for(int i=(int)pv.size()-1;i>=0;i--)cyc.push_back(pv[i]);
 int k=(int)cyc.size();int mi=0;for(int i=1;i<k;i++)if(cyc[i]<cyc[mi])mi=i;vector<int> a(k);for(int i=0;i<k;i++)a[i]=cyc[(mi+i)%k];vector<int> b;b.push_back(a[0]);for(int i=k-1;i>=1;i--)b.push_back(a[i]);if(b<a)a=b;
 printf("Case #%d: %d",tc,k);for(int x:a)printf(" %d",x);printf(" %d\n",a[0]);
 }return 0;}
