#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll INV2 = 500000004LL;
#ifndef DEXTRA
#define DEXTRA 0
#endif

int n; ll Kw;
vector<int> adj[256];
ll lo_[256], hi_[256];
int ord_[256], ordN, par_[256];
vector<int> ch_[256];
ll g_[256], h_[256], dn_[256];
ll cv[256], sv[256], cv1[256];
ll fac_[600], ifac_[600];

static inline ll mdl(ll a){ a%=MOD; if(a<0) a+=MOD; return a; }
ll pw_(ll a, ll e){ ll r=1; a=mdl(a); while(e>0){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1;} return r; }
void prep(){ fac_[0]=1; for(int i=1;i<600;i++) fac_[i]=fac_[i-1]*(ll)i%MOD;
  ifac_[599]=pw_(fac_[599],MOD-2); for(int i=598;i>=0;i--) ifac_[i]=ifac_[i+1]*(ll)(i+1)%MOD; }

void buildRoot(){
  int q[256], qh=0, qt=0; static bool vis[256];
  memset(vis,0,sizeof(vis)); q[qt++]=0; vis[0]=1; par_[0]=-1;
  while(qh<qt){ int u=q[qh++]; for(size_t k=0;k<adj[u].size();k++){ int v=adj[u][k];
    if(!vis[v]){ vis[v]=1; par_[v]=u; q[qt++]=v; } } }
  ordN=qt; for(int i=0;i<qt;i++) ord_[i]=q[i];
  for(int i=0;i<n;i++) ch_[i].clear();
  for(int i=1;i<qt;i++) ch_[par_[q[i]]].push_back(q[i]);
}

void setWin(ll b, ll Lw){
  ll rgt = b + Lw;
  for(int i=0;i<n;i++){
    ll left = lo_[i] > b ? lo_[i] : b;
    ll right = hi_[i] < rgt ? hi_[i] : rgt;
    if(right < left){ cv[i]=0; sv[i]=0; continue; }
    ll cnt = right - left + 1;
    cv[i] = cnt % MOD;
    sv[i] = mdl((left+right)) * (cnt % MOD) % MOD * INV2 % MOD;
  }
}

void calc(ll &W, ll &SW){
  ll w=0, s=0;
  for(int idx=ordN-1; idx>=0; --idx){
    int u = ord_[idx];
    ll cu=cv[u];
    if(cu==0){ g_[u]=0; h_[u]=0; continue; }
    ll sg=0, sh=0, sg2=0, sgh=0;
    for(size_t k=0;k<ch_[u].size();k++){
      int v=ch_[u][k]; ll gv=g_[v];
      if(gv==0) continue;
      ll hv=h_[v];
      sg+=gv; if(sg>=MOD) sg-=MOD;
      sh+=hv; if(sh>=MOD) sh-=MOD;
      sg2=(sg2+gv*gv)%MOD;
      sgh=(sgh+gv*hv)%MOD;
    }
    ll A = mdl(sg*sg%MOD - sg2) * INV2 % MOD;
    ll B = mdl(sg*sh%MOD - sgh);
    ll su=sv[u], om=sg+1; if(om>=MOD) om-=MOD;
    ll gu = cu*om%MOD;
    ll hu = (su*om + cu*sh)%MOD;
    g_[u]=gu; h_[u]=hu;
    w = (w + gu + cu*A)%MOD;
    s = (s + hu + su*A%MOD + cu*B%MOD)%MOD;
  }
  W=w; SW=s;
}

// longest path weight (non-constant nodes count)
int dpathCalc(ll *w){
  int best=0;
  for(int idx=ordN-1; idx>=0; --idx){
    int u=ord_[idx];
    int m1=0,m2=0;
    for(size_t k=0;k<ch_[u].size();k++){
      int dv=(int)dn_[ch_[u][k]];
      if(dv>m1){m2=m1;m1=dv;} else if(dv>m2) m2=dv;
    }
    dn_[u]=(ll)w[u]+m1;
    int cand=(int)w[u]+m1+m2;
    if(cand>best) best=cand;
  }
  return best;
}

struct Res{ ll W, SW; };

Res evalBoth(ll b, ll Lw){ setWin(b,Lw); Res r; calc(r.W,r.SW); return r; }

ll lag_at(ll *P, int D, ll k){
  static ll pre[600], suf[600];
  pre[0]=1;
  for(int m=0;m<=D;m++){ ll t=(k-m)%MOD; if(t<0) t+=MOD; pre[m+1]=pre[m]*t%MOD; }
  suf[D+1]=1;
  for(int m=D;m>=0;m--){ ll t=(k-m)%MOD; if(t<0) t+=MOD; suf[m]=suf[m+1]*t%MOD; }
  ll res=0;
  for(int j=0;j<=D;j++){
    ll term = P[j]*pre[j]%MOD*suf[j+1]%MOD*ifac_[j]%MOD*ifac_[D-j]%MOD;
    if((D-j)&1) term = (MOD-term)%MOD;
    res += term; if(res>=MOD) res-=MOD;
  }
  return res;
}

ll BmaxG;

Res sumWindow(ll Lw){
  ll Bmax = BmaxG;
  static ll bp[1200]; int nb=0;
  bp[nb++]=1; bp[nb++]=Bmax+1;
  for(int i=0;i<n;i++){
    ll cand[4] = {lo_[i]-Lw, lo_[i], hi_[i]-Lw+1, hi_[i]+1};
    for(int k=0;k<4;k++){ ll x=cand[k]; if(x<1) x=1; if(x>Bmax+1) x=Bmax+1; bp[nb++]=x; }
  }
  sort(bp,bp+nb); nb=(int)(unique(bp,bp+nb)-bp);
  Res tot; tot.W=0; tot.SW=0;
  static ll PW[600], PS[600], wd[256];
  int Dmax = n+5;
  for(int j=0;j+1<nb;j++){
    ll x = bp[j], y = bp[j+1]-1;
    if(x > Bmax) break;
    if(y > Bmax) y = Bmax;
    if(x > y) continue;
    ll len = y - x + 1;
    int D;
    if(len==1) D=1;
    else {
      setWin(x,Lw); for(int i=0;i<n;i++) cv1[i]=cv[i];
      setWin(x+1,Lw);
      for(int i=0;i<n;i++) wd[i] = (cv1[i]!=cv[i]) ? 1 : 0;
      D = dpathCalc(wd) + 4 + DEXTRA;
      if(D > Dmax) D = Dmax;
      if(D < 2) D = 2;
    }
    if(len <= D){
      for(ll b=x;b<=y;b++){ Res r=evalBoth(b,Lw); tot.W+=r.W; if(tot.W>=MOD) tot.W-=MOD;
        tot.SW+=r.SW; if(tot.SW>=MOD) tot.SW-=MOD; }
    } else {
      ll cw=0, cs=0; PW[0]=0; PS[0]=0;
      for(int t=0;t<D;t++){
        Res r=evalBoth(x+t,Lw);
        cw+=r.W; if(cw>=MOD) cw-=MOD; cs+=r.SW; if(cs>=MOD) cs-=MOD;
        PW[t+1]=cw; PS[t+1]=cs;
      }
      tot.W += lag_at(PW,D,len); if(tot.W>=MOD) tot.W-=MOD;
      tot.SW += lag_at(PS,D,len); if(tot.SW>=MOD) tot.SW-=MOD;
    }
  }
  return tot;
}

int main(){
  if(scanf("%d %lld",&n,&Kw)!=2) return 0;
  for(int i=0;i<n;i++) scanf("%lld %lld",&lo_[i],&hi_[i]);
  for(int i=0;i<n-1;i++){ int u,v; scanf("%d %d",&u,&v); --u;--v; adj[u].push_back(v); adj[v].push_back(u); }
  prep(); buildRoot();
  BmaxG=0; for(int i=0;i<n;i++) if(hi_[i]>BmaxG) BmaxG=hi_[i];
  Res a = sumWindow(Kw);
  Res b = sumWindow(Kw-1);
  Res c = evalBoth(1,Kw-1);
  ll ans1 = mdl(a.W - b.W + c.W);
  ll ans2 = mdl(a.SW - b.SW + c.SW);
  printf("%lld\n%lld\n",ans1,ans2);
  return 0;
}
