#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K,M; if(!(cin>>N>>K>>M)) return 0;
 long long cap=K+M; long long ans=0;
 for(int i=0;i<N;i++){ long long a; cin>>a; ans+=(a+cap-1)/cap; }
 cout<<ans<<"\n"; return 0;}
