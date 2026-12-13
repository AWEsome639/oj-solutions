#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  int N; cin>>N;
  vector<ll> A(N+1),B(N+1);
  for(int i=1;i<=N;i++) cin>>A[i];
  for(int j=1;j<=N;j++) cin>>B[j];
  map<ll,ll> cnt;
  for(int i=1;i<=N;i++) cnt[A[i]]++;
  for(int j=2;j<=N;j++) cnt[B[j]]++;
  vector<ll> PA(N+1),PB(N+1);
  PA[2]=A[2]; PB[2]=B[2];
  for(int i=3;i<=N;i++) PA[i]=max(PA[i-1],A[i]);
  for(int j=3;j<=N;j++) PB[j]=max(PB[j-1],B[j]);
  vector<ll> a,b;
  for(int i=2;i<=N;i++) a.push_back(PA[i]);
  for(int j=2;j<=N;j++) b.push_back(PB[j]);
  sort(a.begin(),a.end()); sort(b.begin(),b.end());
  map<ll,ll> fa,fb;
  for(ll x:a) fa[x]++;
  for(ll x:b) fb[x]++;
  ll ltA=0;
  for(auto&kv:fa){
    ll v=kv.first, fA=kv.second;
    ll leB=upper_bound(b.begin(),b.end(),v)-b.begin();
    ll fB=fb.count(v)?fb[v]:0;
    ll cells=fA*leB + fB*ltA;
    cnt[v]+=cells;
    ltA+=fA;
  }
  for(auto&kv:fb){
    ll v=kv.first;
    if(!fa.count(v)){
      ll ltB=lower_bound(a.begin(),a.end(),v)-a.begin();
      cnt[v]+=kv.second*ltB;
    }
  }
  ll bestColor=-1, bestCnt=-1;
  for(auto&kv:cnt){
    if(kv.second>bestCnt || (kv.second==bestCnt && kv.first>bestColor)){
      bestCnt=kv.second; bestColor=kv.first;
    }
  }
  cout<<bestColor<<" "<<bestCnt<<"\n";
}
// Time: O(N log N), Memory: O(N)
