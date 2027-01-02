#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int M; long long S; if(!(cin>>M>>S)) return 0;
 vector<long long> pre(M+1,0);
 for(int i=1;i<=M;i++){ long long b; cin>>b; pre[i]=pre[i-1]+b; }
 long long q=S/M, r=S%M;
 int N; cin>>N;
 string out; out.reserve(16*N);
 for(int j=0;j<N;j++){ int L,R; cin>>L>>R;
   long long len=R-L+1;
   long long extra = min<long long>(r, R) - L + 1; if(extra<0) extra=0; if(extra>len) extra=len;
   long long ans = pre[R]-pre[L-1] + q*len + extra;
   out += to_string(ans); out += "\n"; }
 cout<<out; return 0;}
