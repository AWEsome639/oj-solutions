#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int K,M;
if(!(cin>>K>>M)) return 0;
unordered_set<long long> st;
st.reserve(K*2);
for(int i=0;i<K;i++){ long long a; cin>>a; st.insert(a); }
long long ans=0;
for(int j=0;j<M;j++){ long long b; cin>>b; if(st.count(b)) ans++; }
cout<<ans<<'\n';
return 0;}
