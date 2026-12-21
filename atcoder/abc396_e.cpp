#include <bits/stdc++.h>
using namespace std;
int main(){
 int N,M; scanf("%d %d",&N,&M);
 vector<vector<pair<int,int>>> g(N+1);
 for(int i=0;i<M;i++){int x,y,z;scanf("%d %d %d",&x,&y,&z);g[x].push_back({y,z});g[y].push_back({x,z});}
 vector<int> d(N+1,-1), A(N+1); bool bad=false;
 for(int s=1;s<=N;s++){ if(d[s]!=-1) continue;
   vector<int> comp; d[s]=0; queue<int> q; q.push(s);
   while(!q.empty()){int u=q.front();q.pop();comp.push_back(u);
     for(auto&e:g[u]){int v=e.first,w=e.second; if(d[v]==-1){d[v]=d[u]^w; q.push(v);} else if(d[v]!=(d[u]^w)) bad=true;}
   }
   if(bad) break;
   int cnt[31]={0};
   for(int v:comp) for(int b=0;b<31;b++) if((d[v]>>b)&1) cnt[b]++;
   int t=0; for(int b=0;b<31;b++) if(cnt[b] > (int)comp.size()-cnt[b]) t |= (1<<b);
   for(int v:comp) A[v]=d[v]^t;
 }
 if(bad) printf("-1\n");
 else { for(int i=1;i<=N;i++) printf("%d%c",A[i], i==N?'\n':' '); }
 return 0;
}
