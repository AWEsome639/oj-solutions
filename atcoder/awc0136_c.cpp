#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <cmath>
using namespace std;
typedef long long ll;

static int n_;
static vector<ll> H_, tr_;
static void build(int node,int l,int r){
 if(l==r){tr_[node]=H_[l];return;}
 int m=(l+r)/2; build(node*2,l,m); build(node*2+1,m+1,r);
 tr_[node]=max(tr_[node*2],tr_[node*2+1]);
}
static int firstGreater(int node,int l,int r,int ql,ll t){
 if(r<ql||tr_[node]<=t)return -1;
 if(l==r)return l;
 int m=(l+r)/2;
 int res=firstGreater(node*2,l,m,ql,t);
 if(res<0)res=firstGreater(node*2+1,m+1,r,ql,t);
 return res;
}
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;cin>>N; H_.resize(N+1); tr_.assign(4*(N+1),0);
 for(int i=1;i<=N;i++)cin>>H_[i];
 if(N==1){cout<<0<<"\n";return 0;}
 build(1,1,N);
 vector<int> rec; vector<int> rankOf(N+1,0);
 for(int i=1;i<=N;i++){ if(i==1||H_[i]>H_[rec.back()]){rec.push_back(i);rankOf[i]=rec.size();} }
 int T=rec.size();
 vector<int> nge(N+1,0);
 for(int i=1;i<=N;i++) nge[i]=firstGreater(1,1,N,i+1,H_[i]);
 vector<ll> chain(N+2,0);
 for(int i=N;i>=1;i--) chain[i]=1+(nge[i]>0?chain[nge[i]]:0);
 ll best=0;
 for(int i=1;i<=N;i++){
  if(rankOf[i]==0){ if((ll)T>best)best=T; continue; }
  int k=rankOf[i]-1; ll prevH=(k==0?0:H_[rec[k-1]]);
  int p=firstGreater(1,1,N,i+1,prevH);
  ll tot=(ll)k + (p>0?chain[p]:0);
  if(tot>best)best=tot;
 }
 cout<<best<<"\n";return 0;}
