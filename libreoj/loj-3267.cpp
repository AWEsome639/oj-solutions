#include <bits/stdc++.h>
using namespace std;
static const long long MOD=1000000007;
int N,K;
int M;
vector<vector<int>> tr;
vector<int> lazy;
void apply(int o,int f){
    if(f==1) return;
    for(int j=0;j<=K;j++) tr[o][j]=(int)((long long)tr[o][j]*f%MOD);
    lazy[o]=(int)((long long)lazy[o]*f%MOD);
}
void push(int o){
    if(lazy[o]!=1){ apply(o<<1,lazy[o]); apply(o<<1|1,lazy[o]); lazy[o]=1; }
}
void pointAdd(int o,int l,int r,int pos,const vector<int>& nv){
    if(l==r){ for(int j=0;j<=K;j++) tr[o][j]=(tr[o][j]+nv[j])%MOD; return; }
    push(o); int mid=(l+r)>>1;
    if(pos<=mid) pointAdd(o<<1,l,mid,pos,nv);
    else pointAdd(o<<1|1,mid+1,r,pos,nv);
    for(int j=0;j<=K;j++) tr[o][j]=(tr[o<<1][j]+tr[o<<1|1][j])%MOD;
}
void rangeMul(int o,int l,int r,int ql,int qr,int f){
    if(ql>r||qr<l) return;
    if(ql<=l&&r<=qr){ apply(o,f); return; }
    push(o); int mid=(l+r)>>1;
    rangeMul(o<<1,l,mid,ql,qr,f); rangeMul(o<<1|1,mid+1,r,ql,qr,f);
    for(int j=0;j<=K;j++) tr[o][j]=(tr[o<<1][j]+tr[o<<1|1][j])%MOD;
}
vector<int> query(int o,int l,int r,int ql,int qr){
    vector<int> res(K+1,0);
    if(ql>r||qr<l) return res;
    if(ql<=l&&r<=qr){ return tr[o]; }
    push(o); int mid=(l+r)>>1;
    vector<int> a=query(o<<1,l,mid,ql,qr), b=query(o<<1|1,mid+1,r,ql,qr);
    for(int j=0;j<=K;j++) res[j]=(a[j]+b[j])%MOD;
    return res;
}
int main(){
    scanf("%d %d",&N,&K);
    vector<pair<int,int>> seg(N);
    for(int i=0;i<N;i++) scanf("%d %d",&seg[i].first,&seg[i].second);
    sort(seg.begin(),seg.end());
    M=2*N;
    tr.assign(4*M+5, vector<int>(K+1,0));
    lazy.assign(4*M+5,1);
    vector<int> init(K+1,0); init[0]=1;
    pointAdd(1,0,M,0,init);
    for(auto &s:seg){
        int l=s.first, r=s.second;
        vector<int> Lo=query(1,0,M,0,l-1);
        vector<int> Pr=query(1,0,M,0,r-1);
        rangeMul(1,0,M,r,M,2);
        vector<int> nv(K+1,0);
        for(int j=0;j<=K;j++){
            int loPrev=(j>0?Lo[j-1]:0);
            nv[j]=(Pr[j]+loPrev)%MOD;
        }
        pointAdd(1,0,M,r,nv);
    }
    vector<int> Tot=query(1,0,M,0,M);
    vector<vector<long long>> S(K+1,vector<long long>(K+1,0));
    S[0][0]=1;
    for(int i=1;i<=K;i++)
        for(int j=1;j<=i;j++)
            S[i][j]=(S[i-1][j-1]+j*S[i-1][j])%MOD;
    long long ans=0, fact=1;
    for(int j=1;j<=K;j++){
        fact=fact*j%MOD;
        ans=(ans+S[K][j]*fact%MOD*Tot[j])%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
// Time: O(N K log N), Memory: O(N K)
