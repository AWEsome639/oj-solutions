#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,Q;
if(!(cin>>N>>Q)) return 0;
vector<long long> A(N);
for(int i=0;i<N;i++) cin>>A[i];
sort(A.begin(), A.end());
int idx=0;
for(int j=0;j<Q;j++){
  long long T; cin>>T;
  int ub=lower_bound(A.begin(), A.end(), T)-A.begin();
  int cnt=ub-idx;
  if(cnt<0) cnt=0;
  if(ub>idx) idx=ub;
  cout<<cnt<<'\n';
}
return 0;}
