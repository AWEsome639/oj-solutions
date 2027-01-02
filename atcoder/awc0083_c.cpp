#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long M; if(!(cin>>N>>M)) return 0;
 vector<long long> X(N+1), C(N+1);
 for(int i=1;i<=N;i++) cin>>X[i]>>C[i];
 long long ans=0, sum=0; int l=1;
 for(int r=1;r<=N;r++){
   sum += C[r];
   while(sum>M){ sum -= C[l]; l++; }
   if(l<=r){ long long len = X[r]-X[l]; if(len>ans) ans=len; }
 }
 cout<<ans<<"\n"; return 0;}
