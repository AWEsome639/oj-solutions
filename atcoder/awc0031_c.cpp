#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long D; int s,t;
 if(!(cin>>N>>D>>s>>t)) return 0;
 vector<long long> X(N),Y(N);
 for(int i=0;i<N;i++) cin>>X[i]>>Y[i];
 --s;--t;
 vector<int> dist(N,-1); dist[s]=0;
 vector<int> q; q.push_back(s);
 long long D2=D*D;
 for(size_t h=0;h<q.size();h++){
   int v=q[h];
   for(int u=0;u<N;u++){ if(dist[u]!=-1) continue;
     long long dx=X[v]-X[u], dy=Y[v]-Y[u];
     if(dx*dx+dy*dy<=D2){ dist[u]=dist[v]+1; q.push_back(u); if(u==t) break; }
   }
   if(dist[t]!=-1) break;
 }
 cout<<dist[t]<<"\n"; return 0;}
