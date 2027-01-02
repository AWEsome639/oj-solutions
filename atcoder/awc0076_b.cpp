#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
vector<long long> A(N+1), B(N+1);
vector<int> id(N);
for(int i=1;i<=N;i++){ cin>>A[i]>>B[i]; id[i-1]=i; }
sort(id.begin(), id.end(), [&](int x,int y){
  if(B[x]!=B[y]) return B[x]>B[y];
  if(A[x]!=A[y]) return A[x]>A[y];
  return x<y;
});
for(int x: id) cout<<x<<'\n';
return 0;}
