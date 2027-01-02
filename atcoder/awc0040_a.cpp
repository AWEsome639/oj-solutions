#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; long long S; if(!(cin>>N>>M>>S)) return 0;
 vector<long long> P(N); for(int i=0;i<N;i++) cin>>P[i];
 for(int j=0;j<M;j++){ int t; long long q; cin>>t>>q; --t;
   long long x=P[t]*q; S += x - x/2; }
 cout<<S<<"\n"; return 0;}
