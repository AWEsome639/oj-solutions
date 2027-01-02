#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; long long K;
if(!(cin>>N>>K)) return 0;
vector<long long> A(N+1,0), P(N+1,0), PP(N+1,0);
long long totPos=0;
for(int i=1;i<=N;i++){
  cin>>A[i];
  P[i]=P[i-1]+A[i];
  if(A[i]>0) totPos+=A[i];
  PP[i]=totPos;
}
long long best=LLONG_MIN;
for(int l=1; l+(int)K-1<=N; l++){
  int r=l+(int)K-1;
  long long win=P[r]-P[l-1];
  long long posWin=PP[r]-PP[l-1];
  long long cand=win + (totPos-posWin);
  if(cand>best) best=cand;
}
cout<<best<<'\n';
return 0;}
