#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;cin>>N>>M;vector<ll>H(N),T(N);for(auto&x:H)cin>>x;for(auto&x:T)cin>>x;
 vector<ll>d(N+2,0);
 for(int j=0;j<M;j++){int l,r;ll w;cin>>l>>r>>w;d[l]+=w;d[r+1]-=w;}
 ll cur=0;int ans=0;
 for(int i=1;i<=N;i++){cur+=d[i];if(H[i-1]+cur>=T[i-1])ans++;}
 cout<<ans<<endl;return 0;}
