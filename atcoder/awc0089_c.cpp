#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long B; if(!(cin>>N>>B)) return 0;
 vector<long long> P(N+1), C(N);
 for(int i=1;i<=N;i++) cin>>P[i];
 for(int i=1;i<=N-1;i++) cin>>C[i];
 long long cost=0, ps=P[1], ans=0; int l=1;
 for(int r=1;r<=N-1;r++){
   cost += C[r]; ps += P[r+1];
   while(cost>B){ cost -= C[l]; ps -= P[l]; l++; }
   if(ps>ans) ans=ps;
 }
 cout<<ans<<"\n"; return 0;}
