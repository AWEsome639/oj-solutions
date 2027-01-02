#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K; if(!(cin>>N>>K)) return 0;
 vector<long long> A(N);
 for(int i=0;i<N;i++) cin>>A[i];
 sort(A.rbegin(),A.rend());
 long long a1=A[0], a2=A[1];
 if(K==1){ cout<<a1<<"\n"; return 0; }
 long long odd=(K+1)/2, even=K/2;
 cout<<a1*odd + a2*even<<"\n"; return 0;}
