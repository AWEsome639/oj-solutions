#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; long long K; if(!(cin>>N>>M>>K)) return 0;
 vector<long long> A(N+1);
 for(int i=1;i<=N;i++) cin>>A[i];
 long long ans=0;
 for(int j=0;j<M;j++){ int s; int p; long long d; cin>>s>>p>>d;
   long long price = A[p];
   if(s==1) price = max(0LL, A[p]-K);
   ans += price*d;
 }
 cout<<ans<<"\n"; return 0;}
