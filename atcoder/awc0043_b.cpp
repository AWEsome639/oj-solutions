#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<long long>R(N+1);for(int i=1;i<=N;i++)cin>>R[i];
vector<set<int>>adj(N+1);
for(int j=0;j<M;j++){int u,v;cin>>u>>v;adj[u].insert(v);adj[v].insert(u);}
vector<int>ord(N);for(int i=0;i<N;i++)ord[i]=i+1;
sort(ord.begin(),ord.end(),[&](int a,int b){return R[a]>R[b];});
vector<char>done(N+1,0);int partner=0;
for(int idx=0;idx<N;idx++){int x=ord[idx];if(done[x])continue;
 int y=*adj[x].begin();
 done[x]=done[y]=1;
 if(x==1)partner=y; if(y==1)partner=x;
 vector<int>vx(adj[x].begin(),adj[x].end());
 for(int v:vx)adj[v].erase(x);
 adj[x].clear();
 vector<int>vy(adj[y].begin(),adj[y].end());
 for(int v:vy)adj[v].erase(y);
 adj[y].clear();
}
cout<<partner<<"\n";return 0;}
