#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int N,sz;
vector<ll> sum_,sq,lz,len_;
void build(int n){sz=1;while(sz<n)sz<<=1;sum_.assign(2*sz,0);sq.assign(2*sz,0);lz.assign(2*sz,0);len_.assign(2*sz,0);
 for(int i=0;i<sz;i++)len_[sz+i]=(i<n)?1:0;
 for(int i=sz-1;i>=1;i--)len_[i]=len_[2*i]+len_[2*i+1];}
void apply(int p,ll a){ll L=len_[p]%MOD;a%=MOD;
 sq[p]=(sq[p]+2*a%MOD*sum_[p]%MOD+a*a%MOD*L)%MOD;
 sum_[p]=(sum_[p]+a*L)%MOD;lz[p]=(lz[p]+a)%MOD;}
void push(int p){if(lz[p]){apply(2*p,lz[p]);apply(2*p+1,lz[p]);lz[p]=0;}}
void add(int l,int r,ll a,int p=1,int L=0,int R=-1){if(R<0)R=sz;
 if(l<=L&&R<=r){apply(p,a);return;}push(p);int M=(L+R)/2;
 if(l<M)add(l,r,a,2*p,L,M);if(r>M)add(l,r,a,2*p+1,M,R);
 sum_[p]=(sum_[2*p]+sum_[2*p+1])%MOD;sq[p]=(sq[2*p]+sq[2*p+1])%MOD;}
pair<ll,ll> qry(int l,int r,int p=1,int L=0,int R=-1){if(R<0)R=sz;
 if(l<=L&&R<=r)return {sum_[p],sq[p]};push(p);int M=(L+R)/2;ll s=0,q=0;
 if(l<M){auto t=qry(l,r,2*p,L,M);s+=t.first;q+=t.second;}
 if(r>M){auto t=qry(l,r,2*p+1,M,R);s+=t.first;q+=t.second;}
 return {s%MOD,q%MOD};}
ll pw(ll b,ll e){ll r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){int Q;scanf("%d %d",&N,&Q);build(N);
 ll inv2=pw(2,MOD-2);
 while(Q--){int l,r;ll a;scanf("%d %d %lld",&l,&r,&a);
  add(l-1,r,a);
  auto t=qry(l-1,r);
  ll S=t.first,QS=t.second;
  ll ans=((S*S%MOD-QS)%MOD+MOD)%MOD*inv2%MOD;
  printf("%lld\n",ans);}
 return 0;}
