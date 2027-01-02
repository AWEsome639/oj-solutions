#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,L,Q; if(!(cin>>N>>L>>Q)) return 0;
 vector<unsigned long long> S(N+1,0);
 for(int i=1;i<=N;i++){ string s; cin>>s; unsigned long long v=0;
   for(int j=0;j<L;j++){ v<<=1; if(s[j]=='1') v|=1ULL; }
   S[i]=v; }
 for(int q=0;q<Q;q++){
   int M; cin>>M; unsigned long long v=0;
   for(int k=0;k<M;k++){ int c; cin>>c; v |= S[c]; }
   string out;
   for(int j=L-1;j>=0;j--) out.push_back(((v>>j)&1ULL)?'1':'0');
   cout<<out<<"\n";
 }
 return 0;}
