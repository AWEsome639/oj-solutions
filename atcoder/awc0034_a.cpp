#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> C(N); for(int i=0;i<N;i++) cin>>C[i];
 vector<long long> used(N,0); long long ans=0;
 for(int j=0;j<M;j++){ int t; cin>>t; --t; if(used[t]<C[t]){ used[t]++; ans++; } }
 cout<<ans<<"\n"; return 0;}
