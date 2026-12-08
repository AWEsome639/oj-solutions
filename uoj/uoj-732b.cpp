// UOJ #732 【JOISC2022】Fish 2 -- development copy (batched expansion). Verified then promoted.
#include <bits/stdc++.h>
using namespace std;
int n, q;
static vector<long long> a, S;
static vector<char> dead;

static int rd(){int x; if(scanf("%d",&x)!=1) abort(); return x;}

struct Fen{
    int n; vector<long long> t;
    void init(int n_){n=n_; t.assign(n+1,0);}
    void add(int i,long long v){for(;i<=n;i+=i&-i) t[i]+=v;}
    long long sum(int i){long long s=0; for(;i>0;i-=i&-i) s+=t[i]; return s;}
};

struct Seg{
    int n; vector<long long> mx, lz;
    void init(const vector<long long>& v,int n_){ n=n_; mx.assign(4*n+4,0); lz.assign(4*n+4,0); build(1,1,n,v); }
    void build(int o,int l,int r,const vector<long long>& v){
        if(l==r){ mx[o]=v[l]; return; }
        int m=(l+r)>>1; build(o<<1,l,m,v); build(o<<1|1,m+1,r,v);
        mx[o]=max(mx[o<<1],mx[o<<1|1]);
    }
    void push(int o){
        if(lz[o]){ long long z=lz[o];
            mx[o<<1]+=z; lz[o<<1]+=z; mx[o<<1|1]+=z; lz[o<<1|1]+=z; lz[o]=0; }
    }
    void add(int o,int l,int r,int ql,int qr,long long v){
        if(ql>r||qr<l) return;
        if(ql<=l&&r<=qr){ mx[o]+=v; lz[o]+=v; return; }
        push(o); int m=(l+r)>>1;
        add(o<<1,l,m,ql,qr,v); add(o<<1|1,m+1,r,ql,qr,v);
        mx[o]=max(mx[o<<1],mx[o<<1|1]);
    }
    int lastGreater(int o,int l,int r,int ql,int qr,long long U){
        if(ql>r||qr<l||mx[o]<=U) return -1;
        if(l==r) return l;
        push(o); int m=(l+r)>>1;
        int res=lastGreater(o<<1|1,m+1,r,ql,qr,U);
        if(res!=-1) return res;
        return lastGreater(o<<1,l,m,ql,qr,U);
    }
    int firstGreater(int o,int l,int r,int ql,int qr,long long U){
        if(ql>r||qr<l||mx[o]<=U) return -1;
        if(l==r) return l;
        push(o); int m=(l+r)>>1;
        int res=firstGreater(o<<1,l,m,ql,qr,U);
        if(res!=-1) return res;
        return firstGreater(o<<1|1,m+1,r,ql,qr,U);
    }
};
static Fen bit;
static Seg TH, TG;

int main(){
    n=rd();
    a.assign(n+2,0);
    for(int i=1;i<=n;i++){ long long v; if(scanf("%lld",&v)!=1) abort(); a[i]=v; }
    S.assign(n+2,0);
    for(int i=1;i<=n;i++) S[i]=S[i-1]+a[i];
    vector<long long> h(n+2,0), g(n+2,0);
    for(int i=1;i<=n;i++){ h[i]=a[i]+S[i]; g[i]=a[i]-S[i-1]; }
    bit.init(n);
    for(int i=1;i<=n;i++) bit.add(i,a[i]);
    TH.init(h,n); TG.init(g,n);
    dead.assign(n+2,0);
    q=rd();
    while(q--){
        int t=rd();
        if(t==1){
            int x=rd(); long long y; if(scanf("%lld",&y)!=1) abort();
            long long d=y-a[x]; a[x]=y; bit.add(x,d);
            // h[p]=a[p]+S[p]: p==x -> 2d ; p>x -> d
            TH.add(1,1,n,x,x,2*d);
            if(x+1<=n) TH.add(1,1,n,x+1,n,d);
            // g[p]=a[p]-S[p-1]: p==x -> d ; p>x -> -d
            TG.add(1,1,n,x,x,d);
            if(x+1<=n) TG.add(1,1,n,x+1,n,-d);
        } else {
            int L=rd(), R=rd(); int ans=0;
            for(int k=L;k<=R;k++) dead[k]=0;
            for(int i=L;i<=R;i++){
                if(dead[i]) continue;
                int l=i, r=i;
                for(;;){
                    bool ch=false;
                    if(l>L){
                        long long Sr=bit.sum(r);              // S[r]
                        int p=TH.lastGreater(1,1,n,L,l-1,Sr);
                        int qq = (p==-1? L : p+1);
                        if(qq<l){ l=qq; ch=true; }
                    }
                    if(r<R){
                        long long Sl1=bit.sum(l-1);           // S[l-1]
                        int p=TG.firstGreater(1,1,n,r+1,R,-Sl1);
                        int qq = (p==-1? R : p-1);
                        if(qq>r){ r=qq; ch=true; }
                    }
                    if(!ch) break;
                }
                if(l==L && r==R) ++ans;
                else for(int k=l;k<=r;k++) dead[k]=1;
            }
            printf("%d\n",ans);
        }
    }
    return 0;
}
