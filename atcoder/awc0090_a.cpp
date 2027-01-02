#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long ans=0;
 for(int i=0;i<N;i++){ long long a,b; cin>>a>>b; if(a-b>0) ans += a-b; }
 cout<<ans<<"\n"; return 0;}
