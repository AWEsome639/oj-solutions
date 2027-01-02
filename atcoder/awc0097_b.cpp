#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 vector<long long> T(N+1);
 for(int i=1;i<=N;i++) cin>>T[i];
 long long cur=0;
 for(int i=1;i<=K;i++) cur+=T[i];
 long long best=cur;
 for(int i=K+1;i<=N;i++){ cur += T[i]-T[i-K]; if(cur>best) best=cur; }
 cout<<(1000*best)/K<<"\n"; return 0;}
