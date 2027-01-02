#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> L(N+1),R(N+1),P(N+1),Q(N+1);
 for(int i=1;i<=N;i++) cin>>L[i]>>R[i]>>P[i]>>Q[i];
 vector<int> indeg(N+1,0), c0(N+1,-1), c1(N+1,-1);
 bool ok=true;
 for(int j=0;j<M;j++){
   int u,v,b; cin>>u>>v>>b;
   indeg[v]++;
   if(v==1) ok=false;
   if(!(L[u]<L[v] && R[v]<R[u])) ok=false;
   if(P[v]!=Q[u]) ok=false;
   if(b==0){ if(c0[u]!=-1) ok=false; else c0[u]=v; }
   else { if(c1[u]!=-1) ok=false; else c1[u]=v; }
 }
 for(int i=1;i<=N;i++){
   if(i==1){ if(indeg[1]!=0) ok=false; }
   else if(indeg[i]!=1) ok=false;
 }
 for(int u=1;u<=N;u++){
   if(c0[u]!=-1 && c1[u]!=-1){
     if(!(R[c0[u]] < L[c1[u]])) ok=false;
   }
 }
 if(ok){
   vector<int> seen(N+1,0); vector<int> q; q.push_back(1); seen[1]=1; int cnt=0;
   while(!q.empty()){ int u=q.back(); q.pop_back(); cnt++;
     if(c0[u]!=-1 && !seen[c0[u]]){ seen[c0[u]]=1; q.push_back(c0[u]); }
     if(c1[u]!=-1 && !seen[c1[u]]){ seen[c1[u]]=1; q.push_back(c1[u]); }
   }
   if(cnt!=N) ok=false;
 }
 cout<<(ok?"YES":"NO")<<"\n"; return 0;}
