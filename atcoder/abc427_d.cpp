#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N,M,K;scanf("%d %d %d",&N,&M,&K);char S[200005];scanf("%s",S);vector<vector<int>> adj(N+1);for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);}
 vector<char> f(N+1);for(int i=1;i<=N;i++)f[i]=(S[i-1]=='A');
 for(int t=1;t<=2*K;t++){vector<char> g(N+1);bool alice=(t%2==0); // t remaining: t even -> Alice to move
// careful: we compute f_t from f_{t-1}; turn with t moves remaining: t even->Alice
   for(int u=1;u<=N;u++){ if(alice){char any=0;for(int v:adj[u]){if(f[v]){any=1;break;}}g[u]=any;} else {char all=1;for(int v:adj[u]){if(!f[v]){all=0;break;}}g[u]=all;} }
   f.swap(g); }
 printf("%s\n", f[1]?"Alice":"Bob");}return 0;}
