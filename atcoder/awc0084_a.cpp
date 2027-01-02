#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> W(N+1), L(N+1);
 for(int i=1;i<=N;i++) cin>>W[i]>>L[i];
 for(int j=0;j<M;j++){ int p; long long c; cin>>p>>c; W[p]+=c; }
 int ans=0; for(int i=1;i<=N;i++) if(W[i]>L[i]) ans++;
 cout<<ans<<"\n"; return 0;}
