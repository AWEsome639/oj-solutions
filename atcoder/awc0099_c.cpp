#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,Q; if(!(cin>>N>>Q)) return 0;
 vector<int> P(N+1,0);
 for(int i=2;i<=N;i++) cin>>P[i];
 vector<long long> val(N+1,0);
 for(int j=0;j<Q;j++){ int x; long long d; cin>>x>>d; val[x]+=d; }
 vector<long long> res(N+1,0);
 res[1]=val[1];
 for(int i=2;i<=N;i++) res[i]=res[P[i]]+val[i];
 for(int i=1;i<=N;i++){ if(i>1) cout<<" "; cout<<res[i]; }
 cout<<"\n"; return 0;}
