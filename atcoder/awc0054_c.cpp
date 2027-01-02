#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<long long>S(N+1);for(int i=1;i<=N;i++)cin>>S[i];
vector<long long>d(N+2,0);
for(int j=0;j<M;j++){int l,r;long long w;cin>>l>>r>>w;d[l]+=w;d[r+1]-=w;}
long long cur=0,ans=0;
for(int i=1;i<=N;i++){cur+=d[i];if(cur>S[i])ans++;}
cout<<ans<<"\n";return 0;}
