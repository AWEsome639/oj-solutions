#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 long long L,R; if(!(cin>>L>>R)) return 0;
 int N; cin>>N;
 for(int i=0;i<N;i++){ long long l,r; cin>>l>>r;
   L=max(L,l); R=min(R,r);
   long long ans=R-L+1; if(ans<0) ans=0; cout<<ans<<"\n"; }
 return 0;}
