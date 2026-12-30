#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int n,q;
struct Q{int v,a,b,id;};
bool cmpQ(const Q&x,const Q&y){return x.v>y.v;}
struct P{int a,idx;};
bool cmpP(const P&x,const P&y){return x.a>y.a;}
long long b0[100005], b1[100005], b2[100005];
void upd(int i,long long dc,long long ds,long long dq){ for(;i<=n;i+=i&-i){ b0[i]+=dc; b1[i]+=ds; b2[i]+=dq; } }
long long g0[100005], g1[100005], g2[100005];
int par[100005], ln[100005]; bool act[100005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
  if(scanf("%d %d",&n,&q)!=2) return 0;
  vector<P> ps(n);
  for(int i=1;i<=n;i++){ int a; scanf("%d",&a); ps[i-1]={a,i}; par[i]=i; ln[i]=0; act[i]=false; }
  sort(ps.begin(), ps.end(), cmpP);
  vector<Q> qs(q);
  for(int i=0;i<q;i++) scanf("%d %d %d",&qs[i].v,&qs[i].a,&qs[i].b), qs[i].id=i;
  sort(qs.begin(), qs.end(), cmpQ);
  vector<long long> out(q);
  int ptr=0;
  for(int i=0;i<q;i++){
    while(ptr<n && ps[ptr].a>=qs[i].v){
      int x=ps[ptr].idx; ptr++;
      act[x]=true; ln[x]=1; par[x]=x;
      upd(1,1,1,1);
      if(x>1 && act[x-1]){
        int a=find(x), bb=find(x-1);
        long long L=ln[a], M=ln[bb];
        upd(L,-1,-L,-L*L); upd(M,-1,-M,-M*M);
        par[a]=bb; ln[bb]+=ln[a];
        long long Z=ln[bb];
        upd(Z,1,Z,Z*Z);
      }
      if(x<n && act[x+1]){
        int a=find(x), bb=find(x+1);
        long long L=ln[a], M=ln[bb];
        upd(L,-1,-L,-L*L); upd(M,-1,-M,-M*M);
        par[a]=bb; ln[bb]+=ln[a];
        long long Z=ln[bb];
        upd(Z,1,Z,Z*Z);
      }
    }
    long long a=qs[i].a, bb=qs[i].b, twice=0;
    long long A=min(bb, (long long)n+1);
    if(A>a){
      long long lo=a, hi=A-1;
      // prefix sums
      for(int k=0;k<=0;k++){}
      long long s0=0,s1=0,s2=0;
      for(long long t=hi;t>0;t-=t&-t){ s0+=b0[t]; s1+=b1[t]; s2+=b2[t]; }
      for(long long t=lo-1;t>0;t-=t&-t){ s0-=b0[t]; s1-=b1[t]; s2-=b2[t]; }
      twice += s2 + (3-2*a)*s1 + ((a-1)*(a-2))*s0;
    }
    if(A<=n){
      long long s0=0,s1=0;
      for(long long t=n;t>0;t-=t&-t){ s0+=b0[t]; s1+=b1[t]; }
      for(long long t=A-1;t>0;t-=t&-t){ s0-=b0[t]; s1-=b1[t]; }
      long long k2=2*(bb-a+1);
      long long c2=2*(bb-a+1) - bb*bb - bb + a*a - a;
      twice += k2*s1 + c2*s0;
    }
    out[qs[i].id]=twice/2;
  }
  for(int i=0;i<q;i++) printf("%lld\n", out[i]);
  return 0;
}
