#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// SHOI2017: range a_i <- c^{a_i}, range sum mod p.
// Tower values modulo p stabilize after K = (phi-chain length - 1) operations.
// Old code tracked only a boolean "value >= modulus" propagated with a wrong
// heuristic ("once big stays big"), which is false for small moduli/c=2
// (e.g. m=6,c=2: V>=phi=2 does not imply 2^V>=6 when V=2). It failed p=3,p=4.
// Fix: track exact capped values and thresholds: c^V >= m iff V >= T[m],
// where T[m] is the smallest e with c^e >= m; and use exact cap up to 64.
int n,m;
ll P,C;
vector<int> modv;
vector<int> T;
vector<vector<int>> pw1, pw2;
int B=100000;
inline int powc(int d,ll e){
    ll mod=modv[d];
    if(mod==1) return 0;
    return (int)((ll)pw1[d][e%B]*pw2[d][(e/B)]%mod);
}
int main(){
    if(scanf("%d %d %lld %lld",&n,&m,&P,&C)!=4) return 0;
    vector<ll> a(n+1);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    modv.clear(); modv.push_back((int)P);
    while(modv.back()!=1){
        int x=modv.back();
        int res=x, t=x;
        for(int i=2;(ll)i*i<=t;i++){
            if(t%i==0){ while(t%i==0) t/=i; res=res/i*(i-1); }
        }
        if(t>1) res=res/t*(t-1);
        modv.push_back(res);
    }
    int D=(int)modv.size();
    int K=D-1;
    T.assign(D,100);
    for(int d=0;d<D;d++){
        if(modv[d]==1){ T[d]=0; continue; }
        if(C==1){ T[d]=100; continue; }
        ll cur=1; int e=0;
        while(cur<modv[d]){ cur*=C; e++; }
        T[d]=e;
    }
    pw1.assign(D, {}); pw2.assign(D, {});
    for(int d=0;d<D;d++){
        int md=modv[d];
        if(md==1) continue;
        pw1[d].assign(B,0);
        pw1[d][0]=1%md;
        for(int i=1;i<B;i++) pw1[d][i]=(int)((ll)pw1[d][i-1]*(C%md)%md);
        int nextm=(d+1<D)?modv[d+1]:1;
        int qmax=2*nextm/B+3;
        pw2[d].assign(qmax+1,0);
        pw2[d][0]=1%md;
        ll step=(ll)pw1[d][B-1]*(C%md)%md;
        for(int q=1;q<=qmax;q++) pw2[d][q]=(int)((ll)pw2[d][q-1]*step%md);
    }
    int TMAX=K+1;
    vector<vector<int>> val(n+1, vector<int>(TMAX+1,0));
    vector<vector<int>> tmp(D, vector<int>(TMAX+1,0));
    vector<ll> capV(TMAX+1,0);
    for(int i=1;i<=n;i++){
        ll x=a[i];
        capV[0]=x<64?x:64;
        for(int t=1;t<=TMAX;t++){
            if(C==1){ capV[t]=1; }
            else{
                ll r=1; ll prev=capV[t-1];
                for(ll e=0;e<prev;e++){ r*=C; if(r>=64){ r=64; break; } }
                capV[t]=r;
            }
        }
        auto bigf=[&](int d,int t)->bool{
            if(t==0) return x>=modv[d];
            if(modv[d]==1) return true;
            return capV[t-1] >= T[d];
        };
        for(int d=D-1;d>=0;d--){
            int md=modv[d];
            if(md==1){ for(int t=0;t<=TMAX;t++) tmp[d][t]=0; continue; }
            tmp[d][0]=(int)(x%md);
            for(int t=1;t<=TMAX;t++){
                ll e=tmp[d+1][t-1];
                if(bigf(d+1,t-1)) e+=modv[d+1];
                tmp[d][t]=powc(d,e);
            }
        }
        for(int t=0;t<=TMAX;t++) val[i][t]=tmp[0][t];
    }
    vector<ll> segSum(4*n+5,0);
    vector<int> segCnt(4*n+5,0);
    vector<char> segDone(4*n+5,0);
    vector<char> origZero(n+1,0), isZero(n+1,0);
    for(int i=1;i<=n;i++){ origZero[i]=isZero[i]=(a[i]==0); }
    function<void(int,int,int)> build=[&](int node,int l,int r){
        if(l==r){ segSum[node]=val[l][0]%P; segDone[node]=(K==0); return; }
        int mid=(l+r)>>1;
        build(node<<1,l,mid); build(node<<1|1,mid+1,r);
        segSum[node]=(segSum[node<<1]+segSum[node<<1|1])%P;
        segDone[node]=segDone[node<<1]&&segDone[node<<1|1];
    };
    function<void(int,int,int,int,int)> modify=[&](int node,int l,int r,int ql,int qr){
        if(segDone[node]||qr<l||r<ql) return;
        if(l==r){
            if(isZero[l]){
                isZero[l]=0;
                segSum[node]=val[l][1]%P;
                return;
            }
            segCnt[node]++;
            int t;
            if(origZero[l]){ t=segCnt[node]+1; if(t>TMAX) t=TMAX; }
            else { t=segCnt[node]; if(t>K) t=K; }
            segSum[node]=val[l][t]%P;
            if(segCnt[node]>=K) segDone[node]=1;
            return;
        }
        int mid=(l+r)>>1;
        modify(node<<1,l,mid,ql,qr);
        modify(node<<1|1,mid+1,r,ql,qr);
        segSum[node]=(segSum[node<<1]+segSum[node<<1|1])%P;
        segDone[node]=segDone[node<<1]&&segDone[node<<1|1];
    };
    function<ll(int,int,int,int,int)> query=[&](int node,int l,int r,int ql,int qr)->ll{
        if(ql<=l&&r<=qr) return segSum[node];
        int mid=(l+r)>>1; ll res=0;
        if(ql<=mid) res+=query(node<<1,l,mid,ql,qr);
        if(qr>mid) res+=query(node<<1|1,mid+1,r,ql,qr);
        return res%P;
    };
    build(1,1,n);
    while(m--){
        int op,l,r; scanf("%d %d %d",&op,&l,&r);
        if(op==0) modify(1,1,n,l,r);
        else printf("%lld\n",query(1,1,n,l,r)%P);
    }
    return 0;
}
