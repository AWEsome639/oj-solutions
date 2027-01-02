#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;
if(!(cin>>N>>M)) return 0;
vector<long long> H(N+1);
for(int i=1;i<=N;i++) cin>>H[i];
vector<long long> dmg(N+2,0);
for(int j=0;j<M;j++){
  int t; long long d; cin>>t>>d;
  dmg[t]+=d;
  if(t>=2) dmg[t-1]+=d/2;
  if(t<=N-1) dmg[t+1]+=d/2;
}
long long ans=0;
for(int i=1;i<=N;i++) if(H[i]-dmg[i]>=1) ans++;
cout<<ans<<'\n';
return 0;}
