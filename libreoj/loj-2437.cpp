#include <bits/stdc++.h>
using namespace std;
// SCOI2011 floor: tile the grid with L-shaped paths (two perpendicular arms,
// each of positive length; exactly one bend per tile). Profile plug DP with
// 3 states per plug: 0 none, 1 arm that has not bent yet, 2 arm that already
// passed its bend (must go straight or terminate) / both arms already bent.
// Old code used a hand-invented ternary state machine with wrong transitions.
static const int MOD = 20110520;
struct Hash {
    static const int SZ = 1 << 19;
    static const int MASK = SZ - 1;
    vector<int> stamp, key, val, idx;
    int cur;
    vector<int> keys, vals;
    Hash():stamp(SZ,0),key(SZ),val(SZ),idx(SZ),cur(0){ keys.reserve(1<<17); vals.reserve(1<<17); }
    void clear(){ cur++; keys.clear(); vals.clear(); }
    static inline int hs(int x){ unsigned k=(unsigned)x*2654435761u; k^=k>>15; return (int)k & MASK; }
    inline void add(int k,int v){
        int h=hs(k);
        while(stamp[h]==cur && key[h]!=k) h=(h+1)&MASK;
        if(stamp[h]!=cur){ stamp[h]=cur; key[h]=k; val[h]=v; idx[h]=(int)keys.size(); keys.push_back(k); vals.push_back(v); }
        else { int pos=idx[h]; int nv=vals[pos]+v; if(nv>=MOD) nv-=MOD; vals[pos]=nv; }
    }
};
int main(){
    int R,C;
    if(scanf("%d %d",&R,&C)!=2) return 0;
    vector<string> s(R);
    char buf[256];
    for(int i=0;i<R;i++){ scanf("%s",buf); s[i]=buf; }
    if(R<C){
        vector<string> t(C,string(R,'*'));
        for(int i=0;i<R;i++) for(int j=0;j<C;j++) t[j][i]=s[i][j];
        s=t; swap(R,C);
    }
    // R>=C, profile width C <= 10 (R*C<=100)
    Hash cur,nxt;
    cur.clear(); cur.add(0,1);
    auto getp=[](int s,int w){ return (s>>((w-1)*2))&3; };
    auto setp=[](int &s,int w,int v){ s &= ~(3<<((w-1)*2)); s |= (v<<((w-1)*2)); };
    for(int x=0;x<R;x++){
        for(int y=1;y<=C;y++){
            nxt.clear();
            for(size_t si=0; si<cur.keys.size(); si++){
                int ways=cur.vals[si];
                int state=cur.keys[si];
                if(y==1){
                    state <<= 2;
                    if(getp(state,C+2)) continue;
                }
                int p1=getp(state,y), p2=getp(state,y+1);
                auto emit=[&](int v1,int v2){
                    int ns=state;
                    setp(ns,y,v1); setp(ns,y+1,v2);
                    nxt.add(ns,ways);
                };
                if(s[x][y-1]=='*'){
                    if(p1==0 && p2==0) emit(0,0);
                    continue;
                }
                if(p1==0 && p2==0){
                    emit(2,2);
                    emit(0,1);
                    emit(1,0);
                }else if(p1==0 && p2==1){
                    emit(1,0);
                    emit(0,2);
                }else if(p1==0 && p2==2){
                    emit(2,0);
                    emit(0,0);
                }else if(p1==1 && p2==0){
                    emit(0,1);
                    emit(2,0);
                }else if(p1==1 && p2==1){
                    emit(0,0);
                }else if(p1==2 && p2==0){
                    emit(0,0);
                    emit(0,2);
                }
            }
            swap(cur,nxt);
        }
    }
    int ans=0;
    for(size_t si=0; si<cur.keys.size(); si++){
        if(cur.keys[si]==0) ans=cur.vals[si];
    }
    printf("%d\n", ans%MOD);
    return 0;
}
