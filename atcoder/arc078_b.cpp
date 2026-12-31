#include <bits/stdc++.h>
using namespace std;
int N;
vector<vector<int>> adj;
vector<int> bfs(int s){ vector<int> d(N,-1); d[s]=0; vector<int> q{s};
  for(size_t i=0;i<q.size();i++){int x=q[i]; for(int y:adj[x]) if(d[y]<0){d[y]=d[x]+1; q.push_back(y);} } return d; }
int main(){
    scanf("%d",&N); adj.assign(N,{});
    for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b); a--;b--; adj[a].push_back(b); adj[b].push_back(a);}
    auto d1=bfs(0), d2=bfs(N-1);
    int cnt=0; for(int i=0;i<N;i++) if(d1[i]<=d2[i]) cnt++;
    puts(2*cnt>N?"Fennec":"Snuke");
    return 0;
}
