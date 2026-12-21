#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<int>u(M),v(M),w(M);vector<vector<int>> adj(N+1);
 for(int i=0;i<M;i++){scanf("%d %d %d",&u[i],&v[i],&w[i]);adj[u[i]].push_back(i);adj[v[i]].push_back(i);}
 int ans=(1<<30)-1;
 auto reach=[&](int cand){ vector<char> vis(N+1,0); vector<int> st; st.push_back(1); vis[1]=1; while(!st.empty()){int x=st.back();st.pop_back(); if(x==N) return true; for(int id:adj[x]){ if(w[id]&~cand) continue; int y=u[id]^v[id]^x; if(!vis[y]){vis[y]=1;st.push_back(y);} } } return (bool)vis[N]; };
 for(int b=29;b>=0;b--){ int cand=ans^(1<<b); if(reach(cand)) ans=cand; }
 printf("%d\n", ans); return 0;}
