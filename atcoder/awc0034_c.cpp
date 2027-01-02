#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; long long T,C; if(!(cin>>N>>K)) return 0;
 cin>>T>>C;
 vector<long long> A(N+1);
 for(int i=1;i<=N;i++) cin>>A[i];
 vector<long long> diff(N+2,0);
 long long cur=0, ops=0;
 for(int i=1;i<=N;i++){
   cur+=diff[i];
   long long need=T-A[i]-cur;
   if(need>0){ int l=i; if(l>N-K+1) l=N-K+1; if(l<1) l=1;
     ops+=need; diff[l]+=need; diff[l+K]-=need; cur+=need; }
 }
 cout<<ops*C<<"\n"; return 0;}
