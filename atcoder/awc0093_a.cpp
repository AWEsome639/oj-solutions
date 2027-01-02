#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> W(N+1);
 for(int i=1;i<=N;i++) cin>>W[i];
 for(int j=0;j<M;j++){ int K; cin>>K; long long s=0;
   for(int k=0;k<K;k++){ int a; cin>>a; s+=W[a]; }
   cout<<s<<"\n"; }
 return 0;}
