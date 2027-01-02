#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,D; if(!(cin>>N>>D)) return 0;
 vector<long long> T(N+1);
 for(int i=1;i<=N;i++) cin>>T[i];
 long long best=0;
 for(int i=1;i<=N;i++){ long long s=0; for(int j=0;j<D;j++){ long long a; cin>>a; s+= llabs(a-T[i]); } if(s>best) best=s; }
 cout<<best<<"\n"; return 0;}
