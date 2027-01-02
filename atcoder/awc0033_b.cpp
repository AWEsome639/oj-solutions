#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; long long L,R; if(!(cin>>N>>K)) return 0;
 cin>>L>>R;
 vector<long long> c(N);
 for(int i=0;i<N;i++){ long long t; cin>>t;
   if(t<L) c[i]=L-t; else if(t>R) c[i]=t-R; else c[i]=0; }
 sort(c.begin(),c.end());
 long long ans=0; for(int i=0;i<K;i++) ans+=c[i];
 cout<<ans<<"\n"; return 0;}
