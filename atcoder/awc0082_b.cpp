#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K; int M; if(!(cin>>N>>K>>M)) return 0;
 unsigned long long X; cin>>X;
 vector<unsigned long long> Y(M);
 for(int i=0;i<M;i++) cin>>Y[i];
 // count leading zero bits (low bits) of X, limited by N
 long long t=0;
 while(t<N && (((X>>t)&1ULL)==0)) t++;
 if(t>K) t=K;
 int tt=(int)t;
 unsigned long long y0;
 if(tt>=N) y0 = (1ULL<<N)-1ULL;
 else y0 = (X>>tt) | (((1ULL<<tt)-1ULL)<<(N-tt));
 vector<unsigned long long> all; all.reserve(M+1);
 all.push_back(y0);
 for(int i=0;i<M;i++) all.push_back(Y[i]);
 long long best=0;
 for(int p=1;p<=N-1;p++){
   unsigned long long mask = (1ULL<<p)-1ULL;
   long long tot=0;
   for(size_t i=0;i<all.size();i++){ tot += (long long)(all[i]&mask) + (long long)(all[i]>>p); }
   if(tot>best) best=tot;
 }
 cout<<best<<"\n"; return 0;}
