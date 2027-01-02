#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,Q;
if(!(cin>>N>>Q)) return 0;
vector<long long> S(N+1);
for(int i=1;i<=N;i++) cin>>S[i];
vector<int> d(N+2,0);
for(int j=0;j<Q;j++){ int l,r; cin>>l>>r; d[l]++; d[r+1]--; }
long long cur=0;
for(int i=1;i<=N;i++){
  cur+=d[i];
  long long v=S[i]-cur;
  if(v<0) v=0;
  cout<<v;
  if(i<N) cout<<' ';
}
cout<<'\n';
return 0;}
