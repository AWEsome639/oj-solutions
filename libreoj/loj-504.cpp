#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
using namespace std;
static const int MAXN = 500005;
static const int INF = 2100000000;

int n;
int mn[4*MAXN], se[4*MAXN], cnt[4*MAXN];

static inline void pull(int u){
    int l = u<<1, r = l|1;
    int a = mn[l], b = mn[r];
    mn[u] = a < b ? a : b;
    int s = INF, c = 0;
    if(a == mn[u]){ c += cnt[l]; if(se[l] < s) s = se[l]; }
    else if(a < s) s = a;
    if(b == mn[u]){ c += cnt[r]; if(se[r] < s) s = se[r]; }
    else if(b < s) s = b;
    cnt[u] = c; se[u] = s;
}

void build(int u, int l, int r, int* a){
    if(l == r){ mn[u] = a[l]; se[u] = INF; cnt[u] = 1; return; }
    int m = (l+r)>>1;
    build(u<<1, l, m, a); build(u<<1|1, m+1, r, a);
    pull(u);
}

static inline void pushdown(int u){
    int l = u<<1, r = l|1;
    int v = mn[u];
    if(mn[l] < v) mn[l] = v;   // v < se[l] guaranteed
    if(mn[r] < v) mn[r] = v;
}

void chmax_rec(int u, int l, int r, int ql, int qr, int k){
    if(qr < l || r < ql || mn[u] >= k) return;
    if(ql <= l && r <= qr && se[u] > k){ mn[u] = k; return; }
    if(l == r){ if(mn[u] < k) mn[u] = k; return; }  // se==INF so shouldn't reach
    pushdown(u);
    int m = (l+r)>>1;
    chmax_rec(u<<1, l, m, ql, qr, k);
    chmax_rec(u<<1|1, m+1, r, ql, qr, k);
    pull(u);
}

int qmin_rec(int u,int l,int r,int ql,int qr){
    if(qr<l||r<ql) return INF;
    if(ql<=l&&r<=qr) return mn[u];
    pushdown(u);
    int m=(l+r)>>1;
    int a=qmin_rec(u<<1,l,m,ql,qr), b=qmin_rec(u<<1|1,m+1,r,ql,qr);
    return a<b?a:b;
}
int fpos_rec(int u,int l,int r,int ql,int qr,int target){
    if(qr<l||r<ql||mn[u]>target) return -1;
    if(l==r) return l;
    pushdown(u);
    int m=(l+r)>>1;
    int p=fpos_rec(u<<1,l,m,ql,qr,target);
    if(p!=-1) return p;
    return fpos_rec(u<<1|1,m+1,r,ql,qr,target);
}
void setpos_rec(int u,int l,int r,int pos,int val){
    if(l==r){ mn[u]=val; se[u]=INF; cnt[u]=1; return; }
    pushdown(u);
    int m=(l+r)>>1;
    if(pos<=m) setpos_rec(u<<1,l,m,pos,val);
    else setpos_rec(u<<1|1,m+1,r,pos,val);
    pull(u);
}
int outv[2000005];
int outpos[2000005];
int got;

// fast input
static char ibuf[1<<25];
static int ipos = 0;

int main(){
    int sz = fread(ibuf, 1, sizeof(ibuf), stdin);
    (void)sz;
    #define RD(x) { while(ipos < sz && (ibuf[ipos] < '0')) ipos++; long long _v=0; while(ipos<sz && ibuf[ipos]>='0'){ _v=_v*10+(ibuf[ipos]-'0'); ipos++; } x=(int)_v; }
    int tmp;
    RD(n);
    static int a[MAXN];
    for(int i = 1; i <= n; i++){ RD(tmp); a[i] = tmp; }
    build(1, 1, n, a);
    int m; RD(m);
    // output buffer
    static char obuf[1<<25];
    int opos = 0;
    char numbuf[16];
    for(int qi = 0; qi < m; qi++){
        int op; RD(op);
        if(op == 1){
            int l, r, k; RD(l); RD(r); RD(k);
            if(l > r) swap(l, r);
            chmax_rec(1, 1, n, l, r, k);
        } else {
            int l, r, k, x; RD(l); RD(r); RD(k); RD(x);
            if(l > r) swap(l, r);
            got = 0;
            for(int t = 0; t < x; t++){
                int v = qmin_rec(1,1,n,l,r);
                if(v >= k) break;
                int p = fpos_rec(1,1,n,l,r,v);
                outv[got] = v; outpos[got] = p; got++;
                setpos_rec(1,1,n,p,INF);
            }
            for(int t = 0; t < got; t++) setpos_rec(1,1,n,outpos[t],outv[t]);
            if(got < x){
                obuf[opos++] = '-'; obuf[opos++] = '1'; obuf[opos++] = '\n';
            } else {
                for(int i = 0; i < got; i++){
                    int v = outv[i];
                    int len = 0;
                    if(v == 0) numbuf[len++] = '0';
                    while(v > 0){ numbuf[len++] = char('0' + v%10); v /= 10; }
                    while(len > 0) obuf[opos++] = numbuf[--len];
                    obuf[opos++] = (i+1 == got) ? '\n' : ' ';
                }
            }
            if(opos > (1<<25) - 100){ fwrite(obuf, 1, opos, stdout); opos = 0; }
        }
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
