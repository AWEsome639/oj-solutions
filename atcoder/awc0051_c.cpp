#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;long long K;cin>>N>>M>>K;vector<long long>C(N),P(N);
for(int i=0;i<N;i++)cin>>C[i]>>P[i];
vector<int>conf(N,0);
for(int j=0;j<M;j++){int u,v;cin>>u>>v;--u;--v;conf[u]|=1<<v;conf[v]|=1<<u;}
long long ans=0;
for(int m=0;m<(1<<N);m++){
 long long cost=0,prof=0;bool ok=true;
 for(int i=0;i<N;i++)if(m>>i&1){cost+=C[i];prof+=P[i];if(cost>K){ok=false;break;}}
 if(!ok)continue;
 for(int i=0;i<N&&ok;i++)if(m>>i&1){if(conf[i]&m){ok=false;}}
 if(ok)ans=max(ans,prof);
}
cout<<ans<<"\n";return 0;}
