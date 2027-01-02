#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M,K;cin>>N>>M>>K;vector<int>d(N+2,0);
for(int j=0;j<M;j++){int l,r;cin>>l>>r;d[l]++;d[r+1]--;}
int cur=0,ans=0;
for(int i=1;i<=N;i++){cur+=d[i];if(cur>=K)ans++;}
cout<<ans<<"\n";return 0;}
