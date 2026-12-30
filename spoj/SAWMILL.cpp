#include <cstdio>
#include <vector>
#include <algorithm>

static long long P[20005], W[20005], S[20005], f[20005];
static long long xs[20005];
static int nx;

struct Line { long long m, c; };
static Line tree[80005];
static const long long INF = (long long)4e18;

static long long ev(const Line& l, long long x){ return l.m*x + l.c; }

static void add(int node, int l, int r, Line nw){
    int mid = (l+r)>>1;
    bool leftBetter = ev(nw, xs[l]) < ev(tree[node], xs[l]);
    bool midBetter  = ev(nw, xs[mid]) < ev(tree[node], xs[mid]);
    if(midBetter) { Line t = tree[node]; tree[node] = nw; nw = t; }
    if(l==r) return;
    if(leftBetter != midBetter) add(node<<1, l, mid, nw);
    else add(node<<1|1, mid+1, r, nw);
}

static long long query(int node, int l, int r, long long x){
    long long best = ev(tree[node], x);
    if(l==r) return best;
    int mid=(l+r)>>1;
    if(x <= xs[mid]){
        long long v = query(node<<1, l, mid, x);
        if(v<best) best=v;
    } else {
        long long v = query(node<<1|1, mid+1, r, x);
        if(v<best) best=v;
    }
    return best;
}

int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    std::vector<long long> w(n+1), d(n+1);
    for(int i=1;i<=n;i++) scanf("%lld %lld",&w[i],&d[i]);
    P[1]=0;
    for(int i=2;i<=n;i++) P[i]=P[i-1]+d[i-1];
    long long Pend = P[n]+d[n];
    for(int i=1;i<=n;i++){
        W[i]=W[i-1]+w[i];
        S[i]=S[i-1]+w[i]*P[i];
    }
    long long best = -1;
    for(int a=1;a<=n;a++){
        long long c = P[a]*W[a]-S[a] + Pend*(W[n]-W[a]) - (S[n]-S[a]);
        if(best<0||c<best) best=c;
    }
    nx=0;
    for(int b=2;b<=n;b++) xs[nx++]=P[b];
    std::sort(xs, xs+nx);
    if(nx==0){ printf("%lld\n", best); return 0; }
    int sz=4*nx+5;
    for(int i=0;i<sz;i++){ tree[i].m=0; tree[i].c=INF; }
    for(int b=2;b<=n;b++){
        int a=b-1;
        Line nl; nl.m = -W[a]; nl.c = W[a]*P[a];
        add(1,0,nx-1,nl);
        long long q = query(1,0,nx-1,P[b]);
        long long tail = Pend*(W[n]-W[b]) - (S[n]-S[b]);
        long long cand = tail + P[b]*W[b] - S[b] + q;
        if(cand<best) best=cand;
    }
    printf("%lld\n", best);
    return 0;
}
