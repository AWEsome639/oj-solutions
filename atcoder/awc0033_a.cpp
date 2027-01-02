#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 string S,T; cin>>S>>T;
 int mism=0; for(int i=0;i<N;i++) if(S[i]!=T[i]) mism++;
 int ans = mism>K ? mism-K : 0;
 cout<<ans<<"\n"; return 0;}
