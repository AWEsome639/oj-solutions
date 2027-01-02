#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<vector<string>>bk(N);
for(int i=0;i<N;i++){int K;cin>>K;bk[i].resize(K);for(auto&s:bk[i])cin>>s;}
int Q;cin>>Q;
for(int q=0;q<Q;q++){string t;cin>>t;int cnt=0;
 for(int i=0;i<N;i++){bool hit=false;
  for(size_t b=0;b<bk[i].size()&&!hit;b++){const string&s=bk[i][b];
   if(s.size()<t.size())continue;
   size_t k=0;
   for(size_t p=0;p<s.size()&&k<t.size();p++)if(s[p]==t[k])k++;
   if(k==t.size())hit=true;}
  if(hit)cnt++;}
 cout<<cnt<<"\n";}
return 0;}
