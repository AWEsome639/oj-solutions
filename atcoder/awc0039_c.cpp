#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K; if(!(cin>>N>>K)) return 0;
 vector<long long> A(N),B(N);
 for(int i=0;i<N;i++) cin>>A[i];
 for(int i=0;i<N;i++) cin>>B[i];
 long long best=0, sumA=0, sumB=0; int l=0;
 for(int r=0;r<N;r++){
   sumA+=A[r]; sumB+=B[r];
   while(sumB>K){ sumA-=A[l]; sumB-=B[l]; l++; }
   if(sumA>best) best=sumA;
 }
 cout<<best<<"\n"; return 0;}
