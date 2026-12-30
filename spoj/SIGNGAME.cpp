#include <cstdio>
#include <algorithm>
using namespace std;

struct Node { long long s, xp, xs, xb, np, ns, nb; };

static long long sumv[400005], mxp[400005], mxs[400005], mxb[400005];
static long long mnp[400005], mns[400005], mnb[400005];
static bool lz[400005];
static long long arr[100005];

static void pull(int p){
    int l=p*2, r=p*2+1;
    sumv[p]=sumv[l]+sumv[r];
    mxp[p]=max(mxp[l], sumv[l]+mxp[r]);
    mxs[p]=max(mxs[r], sumv[r]+mxs[l]);
    mxb[p]=max(max(mxb[l],mxb[r]), mxs[l]+mxp[r]);
    mnp[p]=min(mnp[l], sumv[l]+mnp[r]);
    mns[p]=min(mns[r], sumv[r]+mns[l]);
    mnb[p]=min(min(mnb[l],mnb[r]), mns[l]+mnp[r]);
}

static void applyNeg(int p){
    sumv[p]=-sumv[p];
    long long t;
    t=mxp[p]; mxp[p]=-mnp[p]; mnp[p]=-t;
    t=mxs[p]; mxs[p]=-mns[p]; mns[p]=-t;
    t=mxb[p]; mxb[p]=-mnb[p]; mnb[p]=-t;
    lz[p]=!lz[p];
}

static void push(int p){
    if(lz[p]){
        applyNeg(p*2); applyNeg(p*2+1);
        lz[p]=false;
    }
}

static void build(int p,int l,int r){
    lz[p]=false;
    if(l==r){
        long long v=arr[l];
        sumv[p]=v; mxp[p]=mxs[p]=mxb[p]=v; mnp[p]=mns[p]=mnb[p]=v;
        return;
    }
    int m=(l+r)/2;
    build(p*2,l,m); build(p*2+1,m+1,r);
    pull(p);
}

static void update(int p,int l,int r,int a,int b){
    if(a<=l && r<=b){ applyNeg(p); return; }
    push(p);
    int m=(l+r)/2;
    if(a<=m) update(p*2,l,m,a,b);
    if(b>m) update(p*2+1,m+1,r,a,b);
    pull(p);
}

static Node query(int p,int l,int r,int a,int b){
    if(a<=l && r<=b) return Node{sumv[p],mxp[p],mxs[p],mxb[p],mnp[p],mns[p],mnb[p]};
    push(p);
    int m=(l+r)/2;
    if(b<=m) return query(p*2,l,m,a,b);
    if(a>m) return query(p*2+1,m+1,r,a,b);
    Node L=query(p*2,l,m,a,b), R=query(p*2+1,m+1,r,a,b), res;
    res.s=L.s+R.s;
    res.xp=max(L.xp, L.s+R.xp);
    res.xs=max(R.xs, R.s+L.xs);
    res.xb=max(max(L.xb,R.xb), L.xs+R.xp);
    res.np=min(L.np, L.s+R.np);
    res.ns=min(R.ns, R.s+L.ns);
    res.nb=min(min(L.nb,R.nb), L.ns+R.np);
    return res;
}

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N;
        scanf("%d",&N);
        for(int i=0;i<N;i++) scanf("%lld",&arr[i]);
        build(1,0,N-1);
        int Q;
        scanf("%d",&Q);
        while(Q--){
            int c,a,b;
            scanf("%d %d %d",&c,&a,&b);
            if(a>b) swap(a,b);
            if(c==0) update(1,0,N-1,a,b);
            else {
                Node r=query(1,0,N-1,a,b);
                printf("%lld\n", r.xb);
            }
        }
    }
    return 0;
}
