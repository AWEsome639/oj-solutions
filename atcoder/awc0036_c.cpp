#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 vector<long long> A(N); long long sum=0, mx=0;
 for(int i=0;i<N;i++){ cin>>A[i]; sum+=A[i]; mx=max(mx,A[i]); }
 long long lo=mx, hi=sum;
 while(lo<hi){ long long mid=(lo+hi)/2;
   int parts=1; long long c=0; bool ok=true;
   for(int i=0;i<N;i++){ if(A[i]>mid){ ok=false; break; } if(c+A[i]>mid){ parts++; c=A[i]; } else c+=A[i]; }
   if(ok && parts<=K+1) hi=mid; else lo=mid+1;
 }
 cout<<lo<<"\n"; return 0;}
