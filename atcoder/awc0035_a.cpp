#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> P(N); for(int i=0;i<N;i++) cin>>P[i];
 for(int j=0;j<M;j++){ int u,v; long long w; cin>>u>>v>>w; --u;--v; P[u]-=w; P[v]+=w; }
 int best=0; for(int i=1;i<N;i++) if(P[i]>P[best]) best=i;
 cout<<best+1<<"\n"; return 0;}
