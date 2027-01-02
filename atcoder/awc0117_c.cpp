#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;cin>>N>>K;
 vector<pair<long long,int>>ev;ev.reserve(2*N);
 for(int i=0;i<N;i++){long long s,e;cin>>s>>e;ev.push_back({s,1});ev.push_back({e,-1});}
 sort(ev.begin(),ev.end(),[](const pair<long long,int>&x,const pair<long long,int>&y){
  if(x.first!=y.first)return x.first<y.first;return x.second<y.second;});
 int cur=0;bool ok=false;
 size_t idx=0;
 while(idx<ev.size()){
  long long t=ev[idx].first;
  while(idx<ev.size()&&ev[idx].first==t&&ev[idx].second==-1){cur--;idx++;}
  while(idx<ev.size()&&ev[idx].first==t&&ev[idx].second==1){cur++;idx++;}
  if(cur>=K)ok=true;
 }
 cout<<(ok?"Yes":"No")<<endl;return 0;}
