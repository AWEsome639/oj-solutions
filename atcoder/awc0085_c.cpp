#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long M; if(!(cin>>N>>M)) return 0;
 vector<long long> dp((size_t)M+1, -1);
 dp[0]=0;
 for(int i=0;i<N;i++){ long long t,p; cin>>t>>p;
   for(long long c=(long long)M; c>=t; c--) if(dp[(size_t)(c-t)]>=0){ long long v=dp[(size_t)(c-t)]+p; if(v>dp[(size_t)c]) dp[(size_t)c]=v; }
 }
 long long best=0; for(long long c=0;c<=M;c++) if(dp[(size_t)c]>best) best=dp[(size_t)c];
 cout<<best<<"\n"; return 0;}
