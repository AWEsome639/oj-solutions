/* core: exact algorithm for UOJ #430, dp with monotone max-stack + chunk convex hulls */
#include <cstdio>
#include <cstring>
#include <algorithm>
typedef long long ll;
typedef __int128 lll;
static const int MAXN = 100005;
static const int CH = 512;
static const ll INF = (ll)4000000000000000000LL;
static ll gl_[MAXN], gt_[MAXN], gw_[MAXN], sw_[MAXN+1], dp_[MAXN];
static int top_;
static ll bL_[MAXN], bV_[MAXN], bMin_[MAXN];
static const int NC = MAXN/CH + 4;
static int hsz_[NC], hptr_[NC];
static ll hv_[NC*CH], hb_[NC*CH];
static bool dirty_[NC];
static ll seg_[4*MAXN];
static void segSet_(int node,int l,int r,int pos,ll val){
    if(l==r){ seg_[node]=val; return; }
    int m=(l+r)>>1;
    if(pos<=m) segSet_(node<<1,l,m,pos,val); else segSet_(node<<1|1,m+1,r,pos,val);
    seg_[node]=std::min(seg_[node<<1],seg_[node<<1|1]);
}
static ll segMin_(int node,int l,int r,int ql,int qr){
    if(ql>r||qr<l) return INF;
    if(ql<=l&&r<=qr) return seg_[node];
    int m=(l+r)>>1;
    return std::min(segMin_(node<<1,l,m,ql,qr),segMin_(node<<1|1,m+1,r,ql,qr));
}
static void rebuild_(int c){
    int lo=c*CH, hi=std::min((c+1)*CH, top_);
    int hs=0;
    for(int k=lo;k<hi;k++){
        ll v=bV_[k], b=bMin_[k];
        while(hs>=2){
            ll v1=hv_[c*CH+hs-2], b1=hb_[c*CH+hs-2];
            ll v2=hv_[c*CH+hs-1], b2=hb_[c*CH+hs-1];
            if((lll)(b2-b1)*(v2-v) >= (lll)(b-b2)*(v1-v2)) hs--; else break;
        }
        hv_[c*CH+hs]=v; hb_[c*CH+hs]=b; hs++;
    }
    hsz_[c]=hs; hptr_[c]=hs-1; dirty_[c]=false;
}
static ll hullVal_(int c,int k,ll x){
    lll t=(lll)x*hv_[c*CH+k]+hb_[c*CH+k];
    if(t>INF) t=INF;
    return (ll)t;
}
static ll chunkQuery_(int c,ll x){
    int p=hptr_[c];
    while(p>0 && hullVal_(c,p-1,x)<=hullVal_(c,p,x)) p--;
    hptr_[c]=p;
    return hullVal_(c,p,x);
}
static ll solve_mod(int n,const ll* gl,const ll* gt,const ll* gw,int chsize){
    for(int i=1;i<=n;i++){ gl_[i]=gl[i]; gt_[i]=gt[i]; gw_[i]=gw[i]; }
    for(int i=n;i>=1;i--) sw_[i]=sw_[i+1]+gw_[i];
    for(int i=0;i<4*MAXN;i++) seg_[i]=INF;
    for(int i=0;i<NC;i++){ hsz_[i]=0; hptr_[i]=0; dirty_[i]=false; }
    dp_[0]=0; segSet_(1,0,n,0,0);
    top_=0;
    for(int i=1;i<=n;i++){
        ll Lnew=i-1, mn=dp_[i-1];
        while(top_>0 && bV_[top_-1]<=gt_[i]){ Lnew=bL_[top_-1]; mn=std::min(mn,bMin_[top_-1]); top_--; }
        bL_[top_]=Lnew; bV_[top_]=gt_[i]; bMin_[top_]=mn;
        dirty_[top_/chsize]=true; top_++;
        ll c=sw_[i+1], li=gl[i], best=INF;
        int lo=0, hi=top_;
        while(lo<hi){ int mid=(lo+hi)>>1; if(bL_[mid]<li) lo=mid+1; else hi=mid; }
        int k0=lo;
        if(!(k0<top_ && bL_[k0]==li)){
            int kp=k0-1;
            ll R=(k0<top_)?(bL_[k0]-1):(i-1);
            ll mnd=segMin_(1,0,n,(int)li,(int)R);
            lll t=(lll)mnd+(lll)c*bV_[kp]; if(t>INF) t=INF;
            best=(ll)t;
        }
        if(k0<top_){
            int c0=k0/chsize, clast=(top_-1)/chsize;
            for(int ch=c0;ch<=clast;ch++){
                int blo=std::max(k0,ch*chsize), bhi=std::min(top_-1,(ch+1)*chsize-1);
                bool whole=(blo==ch*chsize)&&(bhi==std::min((ch+1)*chsize,top_)-1);
                if(whole){ if(dirty_[ch]) rebuild_(ch); best=std::min(best,chunkQuery_(ch,c)); }
                else for(int k=blo;k<=bhi;k++){
                    lll t=(lll)c*bV_[k]+bMin_[k]; if(t>INF) t=INF;
                    if((ll)t<best) best=(ll)t;
                }
            }
        }
        dp_[i]=best; segSet_(1,0,n,i,best);
    }
    return dp_[n];
}
static ll solve(int n,const ll* gl,const ll* gt,const ll* gw){ return solve_mod(n,gl,gt,gw,CH); }
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 1;
    static ll gl[MAXN], gt[MAXN], gw[MAXN];
    for(int i=1;i<=n;i++){ ll a,b,c; if(scanf("%lld %lld %lld",&a,&b,&c)!=3) return 1; gl[i]=a; gt[i]=b; gw[i]=c; }
    printf("%lld\n",solve(n,gl,gt,gw));
    return 0;
}
