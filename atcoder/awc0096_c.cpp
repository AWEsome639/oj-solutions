#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 vector<long long> A(N+1), B(N+1);
 for(int i=1;i<=N;i++) cin>>A[i];
 for(int i=1;i<=N;i++) cin>>B[i];
 vector<long long> ops(N+2,0);
 long long cur=0, ans=0;
 for(int i=1;i<=N;i++){
   if(i-K>=1) cur -= ops[i-K];
   long long need = B[i]-A[i];
   if(cur>need){ cout<<-1<<"\n"; return 0; }
   if(cur<need){
     long long extra = need-cur;
     if(i>N-K+1){ cout<<-1<<"\n"; return 0; }
     ops[i]=extra; cur+=extra; ans+=extra;
   }
 }
 cout<<ans<<"\n"; return 0;}
