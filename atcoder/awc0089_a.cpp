#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,Q; if(!(cin>>N>>Q)) return 0;
 vector<long long> A(N+1);
 long long tot=0;
 for(int i=1;i<=N;i++){ cin>>A[i]; tot+=A[i]; }
 for(int j=0;j<Q;j++){ int d; cin>>d; tot -= A[d]; cout<<tot<<"\n"; }
 return 0;}
