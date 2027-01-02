#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,Q; if(!(cin>>N>>Q)) return 0;
 vector<long long> S(N+1), C(N+1); vector<char> closed(N+1,0);
 for(int i=1;i<=N;i++) cin>>S[i];
 for(int i=1;i<=N;i++) cin>>C[i];
 for(int q=0;q<Q;q++){
   int t; cin>>t;
   if(t==1){ int l,r; long long v; cin>>l>>r>>v;
     for(int i=l;i<=r;i++) if(!closed[i]) C[i]+=v; }
   else if(t==2){ int x; cin>>x; closed[x]=1; }
   else { int l,r; cin>>l>>r; long long s=0;
     for(int i=l;i<=r;i++) if(!closed[i] && C[i]<=0) s+=S[i];
     cout<<s<<"\n"; }
 }
 return 0;}
