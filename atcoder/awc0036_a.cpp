#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 vector<vector<long long>> book(N);
 for(int i=0;i<N;i++){ int m; cin>>m; book[i].resize(m); for(int j=0;j<m;j++) cin>>book[i][j]; }
 int Q; cin>>Q; long long fail=0;
 for(int k=0;k<Q;k++){ int v,d; cin>>v>>d; --v;--d;
   if(book[v][d]>0) book[v][d]--; else fail++; }
 for(int i=0;i<N;i++){ for(size_t j=0;j<book[i].size();j++){ if(j) cout<<" "; cout<<book[i][j]; } cout<<"\n"; }
 cout<<fail<<"\n"; return 0;}
