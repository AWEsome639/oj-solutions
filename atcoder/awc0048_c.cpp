#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<long long>H(N+1);for(int i=1;i<=N;i++)cin>>H[i];
vector<long long>d(N+2,0);
for(int j=0;j<M;j++){int l,r;long long x;cin>>l>>r>>x;d[l]+=x;d[r+1]-=x;}
long long cur=0,ans=0;
for(int i=1;i<=N;i++){cur+=d[i];if(H[i]-cur>=1)ans++;}
cout<<ans<<"\n";return 0;}
