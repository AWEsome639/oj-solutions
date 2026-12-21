#include <bits/stdc++.h>
using namespace std;
static inline int readint(){int c=getchar_unlocked();while(c<'0'||c>'9')c=getchar_unlocked();int x=0;while(c>='0'&&c<='9'){x=x*10+(c-'0');c=getchar_unlocked();}return x;}
int main(){int N=readint();vector<int> head(N+1,-1),nxt(2*(N-1)),to(2*(N-1));int ec=0;
 auto add=[&](int u,int v){to[ec]=v;nxt[ec]=head[u];head[u]=ec++;};
 for(int i=0;i<N-1;i++){int a=readint(),b=readint();add(a,b);add(b,a);}
 vector<int> dist(N+1,-1), q(N); 
 auto bfs=[&](int s){ fill(dist.begin(),dist.end(),-1); int qh=0,qt=0; q[qt++]=s; dist[s]=0; while(qh<qt){int u=q[qh++]; for(int e=head[u];e!=-1;e=nxt[e]){int v=to[e]; if(dist[v]<0){dist[v]=dist[u]+1; q[qt++]=v;}}} };
 bfs(1); int u=1; for(int i=1;i<=N;i++) if(dist[i]>=dist[u]) u=i; // tie->largest: iterate ascending, use > only
 bfs(u); vector<int> du(N+1); du=dist; int w=u; for(int i=1;i<=N;i++) if(dist[i]>=dist[w]) w=i;
 bfs(w); string out; out.reserve(N*8);
 for(int v=1;v<=N;v++){ int ans; if(du[v]>dist[v]) ans=u; else if(dist[v]>du[v]) ans=w; else ans=max(u,w); out+=to_string(ans); out+='\n'; }
 fwrite(out.data(),1,out.size(),stdout); return 0;}
