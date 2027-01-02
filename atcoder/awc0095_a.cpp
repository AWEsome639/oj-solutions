#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> D(N+1,0);
 for(int i=0;i<M;i++){
   int p,K; long long C; cin>>p>>C>>K;
   D[p]+=C;
   long long share = C/K;
   for(int k=0;k<K;k++){ int b; cin>>b; D[b]-=share; }
 }
 for(int j=1;j<=N;j++) cout<<D[j]<<"\n";
 return 0;}
