#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M,K; if(!(cin>>N>>M>>K)) return 0;
 vector<long long> V(N); vector<int> C(N); vector<vector<int>> T(N);
 for(int i=0;i<N;i++){cin>>V[i]>>C[i]; T[i].resize(C[i]); for(int j=0;j<C[i];j++) cin>>T[i][j];}
 vector<int> ord(N); iota(ord.begin(),ord.end(),0);
 sort(ord.begin(),ord.end(),[&](int a,int b){ if(V[a]!=V[b]) return V[a]>V[b]; return a<b; });
 vector<int> cnt(M+1,0);
 for(int k=0;k<K;k++){ for(int x: T[ord[k]]) cnt[x]++; }
 int ans=0; for(int x=1;x<=M;x++) if(cnt[x]==K) ans++;
 cout<<ans<<"\n"; return 0;}
