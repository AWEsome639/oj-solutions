#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long ans=0;
 for(int i=0;i<N;i++){ long long a,t; cin>>a>>t; ans += a*t; }
 cout<<ans<<"\n"; return 0;}
