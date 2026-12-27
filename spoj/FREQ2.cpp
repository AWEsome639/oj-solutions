#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];
static int ipos=0, ilen=0;
static inline int readInt(){
    if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; }
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')){ ipos++; if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; } }
    int x=0;
    while(true){
        while(ipos<ilen && ibuf[ipos]>='0' && ibuf[ipos]<='9'){ x=x*10+(ibuf[ipos]-'0'); ipos++; }
        if(ipos<ilen) break;
        ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0;
        if(ilen<=0) break;
        if(ibuf[0]<'0'||ibuf[0]>'9') break;
    }
    return x;
}
struct Query { int l, r, idx, blk; };
int main(){
    int n=readInt(), q=readInt();
    if(n<=0) return 0;
    vector<int> a(n); int mxv=0;
    for(int i=0;i<n;i++){ a[i]=readInt(); if(a[i]>mxv) mxv=a[i]; }
    int B=max(1,(int)(n / max(1.0, sqrt((double)q))));
    if(B<1) B=1;
    vector<Query> qs(q);
    for(int i=0;i<q;i++){
        int l=readInt(), r=readInt();
        qs[i]={l,r,i,l/B};
    }
    sort(qs.begin(), qs.end(), [](const Query&A,const Query&B){
        if(A.blk!=B.blk) return A.blk<B.blk;
        if(A.blk&1) return A.r>B.r;
        return A.r<B.r;
    });
    vector<int> freq(mxv+2,0), freqCnt(n+2,0), ans(q,0);
    int curL=0, curR=-1, curMax=0;
    auto add=[&](int pos){
        int v=a[pos];
        int old=freq[v];
        if(old>0) freqCnt[old]--;
        freq[v]=old+1;
        freqCnt[old+1]++;
        if(old+1>curMax) curMax=old+1;
    };
    auto rem=[&](int pos){
        int v=a[pos];
        int old=freq[v];
        freqCnt[old]--;
        freq[v]=old-1;
        if(old-1>0) freqCnt[old-1]++;
        while(curMax>0 && freqCnt[curMax]==0) curMax--;
    };
    for(auto &qu: qs){
        while(curL>qu.l){ curL--; add(curL); }
        while(curR<qu.r){ curR++; add(curR); }
        while(curL<qu.l){ rem(curL); curL++; }
        while(curR>qu.r){ rem(curR); curR--; }
        ans[qu.idx]=curMax;
    }
    string out; out.reserve((size_t)q*7);
    for(int i=0;i<q;i++){ out += to_string(ans[i]); out += '\n'; }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
