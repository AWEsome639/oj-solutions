#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; long long L; if(!(cin>>N>>L>>K)) return 0;
 vector<long long> A(N); for(int i=0;i<N;i++) cin>>A[i];
 sort(A.begin(),A.end());
 long long s=0; int ans=0;
 for(int i=0;i<N;i++){ if(i+1>K+1) break; s+=A[i]; if(s<=L) ans=i+1; else break; }
 cout<<ans<<"\n"; return 0;}
