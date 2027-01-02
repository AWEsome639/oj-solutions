#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long R; if(!(cin>>N>>R)) return 0;
 long long ans=0;
 for(int i=0;i<N;i++){ long long x,y,p,qq; cin>>x>>y>>p>>qq;
   long long dx=x-p, dy=y-qq; if(dx*dx+dy*dy<=R*R) ans++; }
 cout<<ans<<"\n"; return 0;}
