#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*4);
 while(T--){int N,M;scanf("%d %d",&N,&M);vector<vector<int>> adj(N);for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);u--;v--;adj[u].push_back(v);adj[v].push_back(u);}
  int W;scanf("%d",&W);vector<string>S(N);for(int i=0;i<N;i++)cin>>S[i];
  int tot=N*W;vector<int> outdeg(tot,0);vector<unsigned char> dead(tot,0);vector<int> q;q.reserve(tot);
  for(int v=0;v<N;v++)for(int d=0;d<W;d++){
    if(S[v][d]!='o')continue;
    int nd=(d+1)%W;int cnt=0;
    if(S[v][nd]=='o')cnt++;
    for(size_t k=0;k<adj[v].size();k++){int u=adj[v][k];if(S[u][nd]=='o')cnt++;}
    int id=v*W+d;outdeg[id]=cnt;if(cnt==0){dead[id]=1;q.push_back(id);}
  }
  for(size_t head=0;head<q.size();head++){int id=q[head];int v=id/W,d=id%W;int pd=(d-1+W)%W;
    // predecessors: (w,pd) with w==v or w adj v
    if(S[v][pd]=='o'){int pid=v*W+pd;if(!dead[pid]){outdeg[pid]--;if(outdeg[pid]==0){dead[pid]=1;q.push_back(pid);}}}
    for(size_t k=0;k<adj[v].size();k++){int w=adj[v][k];if(S[w][pd]=='o'){int pid=w*W+pd;if(!dead[pid]){outdeg[pid]--;if(outdeg[pid]==0){dead[pid]=1;q.push_back(pid);}}}}
  }
  bool ok=false;for(int v=0;v<N;v++)if(S[v][0]=='o'&&!dead[v*W]){ok=true;break;}
  out+=ok?"Yes\n":"No\n";
 }
 fputs(out.c_str(),stdout);return 0;}
