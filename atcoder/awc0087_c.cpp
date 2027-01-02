#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K; if(!(cin>>N>>K)) return 0;
 vector<long long> A(N);
 for(int i=0;i<N;i++) cin>>A[i];
 vector<long long> D;
 for(int i=1;i<N;i++) D.push_back(llabs(A[i]-A[i-1]));
 long long sum=0; int l=0; int best=INT_MAX;
 for(int r=0;r<(int)D.size();r++){
   sum += D[r];
   while(l<=r && sum-D[l]>=K){ sum-=D[l]; l++; }
   if(sum>=K){ int len=r-l+1; if(len<best) best=len; }
 }
 if(best==INT_MAX) cout<<-1<<"\n"; else cout<<best+1<<"\n";
 return 0;}
