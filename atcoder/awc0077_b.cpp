#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; long long M; int K;
if(!(cin>>N>>M>>K)) return 0;
vector<long long> P(N+1,0);
for(int i=1;i<=N;i++){ long long a; cin>>a; P[i]=P[i-1]+a; }
long long total=0;
for(int k=1;k<=K;k++) total += N-k+1;
vector<long long> v;
v.reserve((size_t)total);
for(int k=1;k<=K;k++){
  for(int l=1; l+k-1<=N; l++) v.push_back(P[l+k-1]-P[l-1]);
}
nth_element(v.begin(), v.begin()+(M-1), v.end(), greater<long long>());
long long ans=0;
for(long long i=0;i<M;i++) ans+=v[(size_t)i];
cout<<ans<<'\n';
return 0;}
