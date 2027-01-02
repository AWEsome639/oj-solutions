#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> S(N), T(M);
 for(int i=0;i<N;i++) cin>>S[i];
 for(int j=0;j<M;j++) cin>>T[j];
 sort(T.begin(),T.end());
 for(int i=0;i<N;i++){ long long c = upper_bound(T.begin(),T.end(),S[i])-T.begin(); cout<<c<<"\n"; }
 return 0;}
