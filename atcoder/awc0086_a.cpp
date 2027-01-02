#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long XA,YA,R; if(!(cin>>N>>XA>>YA>>R)) return 0;
 __int128 r2 = (__int128)R*R;
 long long ans=0;
 for(int i=0;i<N;i++){ long long x,y,p; cin>>x>>y>>p;
   __int128 dx=x-XA, dy=y-YA;
   if(dx*dx+dy*dy <= r2) ans+=p;
 }
 cout<<ans<<"\n"; return 0;}
