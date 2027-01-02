#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> A(N+2,0);
 for(int i=1;i<=N;i++) cin>>A[i];
 vector<long long> d(N+2,0);
 for(int j=0;j<M;j++){ int l,r; long long x; cin>>l>>r>>x; d[l]+=x; d[r+1]-=x; }
 long long cur=0;
 for(int i=1;i<=N;i++){ cur+=d[i]; long long v=A[i]+cur;
   if(i>1) cout<<" "; cout<<v; }
 cout<<"\n"; return 0;}
