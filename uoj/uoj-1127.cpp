// UOJ #1127 【CSP-S 2026】迁徙 — 标准IO, O(N) DP
// 结构: R_i = max j (x_j - x_i <= d)；最短路径数只沿 R 轨道分层变化
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static char ibuf[1<<16]; static int ipos=0,ilen=0;
static inline int gc(){ if(ipos==ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return -1;} return ibuf[ipos++]; }
static inline bool rdi(ll&o){ int c=gc(); while(c!=-1&&(c<'0'||c>'9')&&c!='-') c=gc(); if(c==-1) return false; bool ng=false; if(c=='-'){ng=true;c=gc();} ll v=0; while(c>='0'&&c<='9'){v=v*10+(c-'0');c=gc();} o=ng?-v:v; return true; }
int main(){
  ll c0,tc; if(!rdi(c0)||!rdi(tc)) return 0;
  vector<ll> x; vector<int> R; vector<ll> T,S,EH; vector<char> fl; ll d=0;
  for(ll CASE=0;CASE<tc;CASE++){
    ll nn,dd; if(!rdi(nn)||!rdi(dd)) break;
    int n=(int)nn; d=dd;
    x.assign(n+2,0);
    for(int i=1;i<=n;i++) rdi(x[i]);
    R.assign(n+2,0);
    int r=0;
    for(int i=1;i<=n;i++){ if(r<i) r=i; while(r+1<=n && (__int128)x[r+1]-x[i]<=d) r++; R[i]=r; }
    fl.assign(n+2,0);
    for(int p=2;p<=n;p++) fl[p]=(R[p-1]==R[p])?1:0;
    // V(q)
    auto Vv=[&](int q)->ll{ if(q<3) return 0; ll a=R[q-1], b=max((ll)q,(ll)R[q-2]); return a>b?a-b:0; };
    // T[q]
    T.assign(n+2,0);
    for(int q=n;q>=1;q--){
      if(R[q]==q){ T[q]=0; continue; }
      ll v1 = (q>=2)? (ll)R[q]-max((ll)q,(ll)R[q-1]) : 0; if(v1<0) v1=0;
      T[q]=v1 + (fl[q]?0:T[R[q]]);
    }
    // S[p]
    S.assign(n+2,0);
    for(int p=n;p>=1;p--){
      if(R[p]==p||fl[p]){ S[p]=0; continue; }
      ll w=0;
      if(R[p]>=p+2 && R[p-1]<=R[p]-2) w=Vv(R[p]);
      S[p]=w + S[R[p]];
    }
    // EH[p]
    EH.assign(n+2,0);
    for(int p=n;p>=1;p--){
      if(R[p]==p){ EH[p]=0; continue; }
      int q=R[p];
      if(fl[q]){
        ll e=0;
        bool ca = (q>=3) && (R[q-2]<R[q]);
        bool cb = (p>=2) && (R[p-1]<=R[p]-2);
        if(ca&&cb) e=T[R[q]];
        EH[p]=e;
      } else EH[p]=EH[q];
    }
    ll ans=0;
    for(int u=1;u<=n;u++){
      ll a=0; if(R[u]>=u+2) a=Vv(R[u]);
      ans += a + S[R[u]];
      int q=R[u];
      if(q!=u){
        if(fl[q]){ if((q>=3)&&(R[q-2]<R[q])) ans += T[R[q]]; }
        else ans += EH[q];
      }
    }
    printf("%lld\n",ans);
  }
  return 0;
}
