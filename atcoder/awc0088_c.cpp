#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> A(N+1);
 for(int i=1;i<=N;i++) cin>>A[i];
 vector<pair<int,int>> seg(M);
 for(int j=0;j<M;j++){ int l,r; cin>>l>>r; seg[j]={l,r}; }
 sort(seg.begin(),seg.end());
 long long ans=0; int curL=-1, curR=-1;
 vector<long long> pre(N+1,0);
 for(int i=1;i<=N;i++) pre[i]=pre[i-1]+A[i];
 for(int j=0;j<M;j++){
   int l=seg[j].first, r=seg[j].second;
   if(l>curR){ if(curR>=0) ans += pre[curR]-pre[curL-1]; curL=l; curR=r; }
   else if(r>curR) curR=r;
 }
 if(curR>=0) ans += pre[curR]-pre[curL-1];
 cout<<ans<<"\n"; return 0;}
