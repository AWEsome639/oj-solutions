#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
vector<long long> pre(N+1,0);
for(int i=1;i<=N;i++){ long long w; cin>>w; pre[i]=pre[i-1]+w; }
long long S=pre[N];
unordered_set<long long> st;
st.reserve(N*2);
for(int i=1;i<=N;i++) st.insert(pre[i]);
long long best=1;
for(int i=1;i<N;i++){
  long long p=pre[i];
  if(S % p) continue;
  long long k=S/p;
  if(k<=best) continue;
  if(k>N) continue;
  bool ok=true;
  for(long long j=1;j<k;j++){ if(st.find(j*p)==st.end()){ ok=false; break; } }
  if(ok) best=k;
}
cout<<best<<'\n';
return 0;}
