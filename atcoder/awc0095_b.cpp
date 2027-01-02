#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; long long K; if(!(cin>>N>>M>>K)) return 0;
 vector<long long> H(N);
 for(int i=0;i<N;i++) cin>>H[i];
 long long pmax=0;
 for(int j=0;j<M;j++){ long long p; cin>>p; if(p>pmax) pmax=p; }
 sort(H.begin(),H.end());
 long long cnt=0;
 for(int i=0;i<N;i++){
   long long need = (H[i]+pmax-1)/pmax;
   if(K>=need){ K-=need; cnt++; } else break;
 }
 cout<<cnt<<"\n"; return 0;}
