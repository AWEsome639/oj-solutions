#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 vector<long long> r;
 for(int i=0;i<N;i++){ int C; cin>>C; vector<long long> v(C);
   for(int j=0;j<C;j++) cin>>v[j];
   sort(v.begin(),v.end()); r.push_back(v[(C-1)/2]); }
 sort(r.rbegin(),r.rend());
 long long ans=0;
 for(int i=0;i<K && i<N;i++){ if(r[i]>0) ans+=r[i]; else break; }
 cout<<ans<<"\n"; return 0;}
