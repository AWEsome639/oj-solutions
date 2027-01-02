#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 vector<long long> A(N+1);
 for(int i=1;i<=N;i++) cin>>A[i];
 long long cur=0;
 for(int i=1;i<=K;i++) cur+=A[i];
 long long best=cur;
 for(int i=K+1;i<=N;i++){ cur += A[i]-A[i-K]; if(cur>best) best=cur; }
 cout<<best<<"\n"; return 0;}
