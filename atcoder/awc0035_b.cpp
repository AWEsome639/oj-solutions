#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> D(N),Ss(M);
 for(int i=0;i<N;i++) cin>>D[i];
 for(int i=0;i<M;i++) cin>>Ss[i];
 sort(Ss.begin(),Ss.end());
 long long ans=0;
 for(int i=0;i<N;i++){
   long long d=D[i];
   int pos=lower_bound(Ss.begin(),Ss.end(),d)-Ss.begin();
   long long best=LLONG_MAX;
   if(pos<M) best=min(best, llabs(Ss[pos]-d));
   if(pos>0) best=min(best, llabs(Ss[pos-1]-d));
   ans+=best;
 }
 cout<<ans<<"\n"; return 0;}
