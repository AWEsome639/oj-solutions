#include <bits/stdc++.h>
#include <unistd.h>
using namespace std;
typedef long long ll;
// CEOI2011 Treasure Hunt (interactive).
// Tree is built by adding chains below existing nodes. Represent the tree as
// "chains": each P operation creates one chain whose nodes are consecutive
// labels and consecutive depths. Old code walked up chain-by-chain inside
// liftTo(), which is O(#chains) per query (O(n^2) worst case) and TLE'd.
// Use binary lifting over chains for LCA and for level-ancestor queries:
// every query now takes O(log n).
static const int MAXC = 400005;
static const int LOG = 20;
int chainCnt = 0;
ll baseLabel[MAXC];
int chainLen[MAXC];
ll depthBase[MAXC];
int topCh[MAXC];
int topOff[MAXC];
int ad[MAXC];
int anc[LOG][MAXC];

struct FastIn {
    static const int SZ = 1 << 20;
    char buf[SZ]; int p, n;
    FastIn():p(0),n(0){}
    inline char gc(){ if(p>=n){ int r; do { r=(int)read(0,buf,SZ); } while(r<0 && errno==EINTR); n=r; p=0; if(n<=0) return 0; } return buf[p++]; }
    char nextNonSpace(){ char c; do c=gc(); while(c && c<=' '); return c; }
    template<typename T> bool readInt(T &x){
        char c=gc(); while(c && (c<'0'||c>'9') && c!='-') c=gc();
        if(!c) return false; bool neg=false; if(c=='-'){neg=true;c=gc();}
        x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
        if(neg) x=-x; return true;
    }
} in;

inline int resolve(ll x){
    int lo=0, hi=chainCnt-1;
    while(lo<hi){
        int mid=(lo+hi+1)>>1;
        if(baseLabel[mid]<=x) lo=mid; else hi=mid-1;
    }
    return lo;
}
int lcaChain(int c1,int c2){
    if(ad[c1]<ad[c2]) swap(c1,c2);
    int diff=ad[c1]-ad[c2];
    for(int j=0;j<LOG;j++) if(diff>>j&1) c1=anc[j][c1];
    if(c1==c2) return c1;
    for(int j=LOG-1;j>=0;j--) if(anc[j][c1]!=anc[j][c2]){ c1=anc[j][c1]; c2=anc[j][c2]; }
    return anc[0][c1];
}
int entryOffset(int desc,int top){
    // desc is a strict descendant chain of top; return offset in top where path enters
    int steps=ad[desc]-ad[top]-1;
    int cur=desc;
    for(int j=0;j<LOG;j++) if(steps>>j&1) cur=anc[j][cur];
    return topOff[cur];
}
ll ancestorAtDepth(int c,ll off,ll target){
    if(depthBase[c]<=target) return baseLabel[c]+(target-depthBase[c]);
    int cur=c;
    for(int j=LOG-1;j>=0;j--){
        int a=anc[j][cur];
        if(a!=-1 && depthBase[a]>target) cur=a;
    }
    int p=anc[0][cur];
    if(p<0) return baseLabel[0]; // should not happen for valid target depth >=1
    return baseLabel[p]+(target-depthBase[p]);
}
int main(){
    baseLabel[0]=1; chainLen[0]=1; depthBase[0]=1; topCh[0]=-1; topOff[0]=0; ad[0]=0;
    for(int j=0;j<LOG;j++) anc[j][0]=-1;
    chainCnt=1;
    ll nextLabel=2;
    int q;
    if(!in.readInt(q)) return 0;
    for(int i=0;i<q;i++){
        char op=in.nextNonSpace();
        int u; in.readInt(u);
        if(op=='P'){
            int s; in.readInt(s);
            int cu=resolve(u);
            int ou=(int)(u-baseLabel[cu]);
            ll du=depthBase[cu]+ou;
            int c=chainCnt++;
            baseLabel[c]=nextLabel; chainLen[c]=s;
            depthBase[c]=du+1; topCh[c]=cu; topOff[c]=ou;
            ad[c]=ad[cu]+1;
            anc[0][c]=cu;
            for(int j=1;j<LOG;j++){
                int mid=anc[j-1][c];
                anc[j][c]=(mid==-1)?-1:anc[j-1][mid];
            }
            nextLabel+=s;
        }else{
            int v; in.readInt(v);
            int cu=resolve(u), ou=(int)(u-baseLabel[cu]);
            int cv=resolve(v), ov=(int)(v-baseLabel[cv]);
            ll du=depthBase[cu]+ou, dv=depthBase[cv]+ov;
            int lc, lOff;
            if(cu==cv){ lc=cu; lOff=min(ou,ov); }
            else{
                lc=lcaChain(cu,cv);
                if(lc==cu){ lOff=min(ou, entryOffset(cv,cu)); }
                else if(lc==cv){ lOff=min(ov, entryOffset(cu,cv)); }
                else{ lOff=min(entryOffset(cu,lc), entryOffset(cv,lc)); }
            }
            ll dl=depthBase[lc]+lOff;
            ll d=du+dv-2*dl;
            ll k=d/2;
            ll ans;
            if(k<=du-dl) ans=ancestorAtDepth(cu,ou,du-k);
            else ans=ancestorAtDepth(cv,ov,dv-(d-k));
            printf("%lld\n",ans);
            fflush(stdout);
        }
    }
    return 0;
}
