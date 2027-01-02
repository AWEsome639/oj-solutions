#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K; if(!(cin>>N>>K)) return 0;
 vector<long long> X(N); for(int i=0;i<N;i++) cin>>X[i];
 sort(X.begin(),X.end());
 int best=0, l=0;
 for(int r=0;r<N;r++){ while(X[r]-X[l]>K) l++; best=max(best,r-l+1); }
 cout<<best<<"\n"; return 0;}
