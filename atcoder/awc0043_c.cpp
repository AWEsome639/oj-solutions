#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<int>P(N+1,0);for(int i=2;i<=N;i++)cin>>P[i];
vector<long long>W(N+1);for(int i=1;i<=N;i++)cin>>W[i];
vector<long long>S(W);
vector<long long>mn(N+1,0),mx(N+1,0);vector<int>cc(N+1,0);
for(int i=N;i>=1;i--){if(i>1){int p=P[i];cc[p]++;
   if(cc[p]==1){mn[p]=S[i];mx[p]=S[i];}else{mn[p]=min(mn[p],S[i]);mx[p]=max(mx[p],S[i]);}
   S[p]+=S[i];}}
long long ans=0;
for(int v=1;v<=N;v++)if(cc[v]>=2)ans=max(ans,mx[v]-mn[v]);
cout<<ans<<"\n";return 0;}
