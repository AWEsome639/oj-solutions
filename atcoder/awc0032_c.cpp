#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,Q; if(!(cin>>N>>Q)) return 0;
 vector<pair<long long,long long>> a(N);
 for(int i=0;i<N;i++) cin>>a[i].first>>a[i].second;
 sort(a.begin(),a.end());
 vector<long long> pre(N+1,0);
 for(int i=0;i<N;i++) pre[i+1]=pre[i]+a[i].second;
 vector<long long> Y(N);
 for(int i=0;i<N;i++) Y[i]=a[i].first;
 for(int j=0;j<Q;j++){ long long L; cin>>L;
   int idx=lower_bound(Y.begin(),Y.end(),L)-Y.begin();
   cout<<pre[N]-pre[idx]<<"\n"; }
 return 0;}
