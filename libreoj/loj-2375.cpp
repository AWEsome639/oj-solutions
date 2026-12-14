#include <bits/stdc++.h>
using namespace std;
// SCOI2012 Cats Invasion.
// Choose a simple S-T path (all other cells can be blocked by obstacles) and
// place at most K towers on non-path cells to maximize the number of adjacent
// (8-neighbourhood) tower-path pairs. Free cells must form a chordless
// (induced) S-T path: any orthogonal adjacency between non-consecutive path
// cells would give the cat a shortcut of lower damage.
// Plug DP over rows: profile plugs (bracket-matched pairs + independent plugs
// connected to S/T), previous-row/current-row cell types (0 empty/obstacle,
// 1 path, 2 tower), used towers, closed flag. Old code used a broken
// connectivity model (labels+done flag without non-crossing bracket matching)
// and exploded the state space (unordered_map with full State keys) -> WA/TLE.
// Optimized flat hash table + compact 64-bit key.
static const int MOD_NOT_USED = 0;
struct Builder {
    size_t cap, mask;
    vector<unsigned long long> key;
    vector<int> val;
    vector<int> stamp;
    vector<int> slots;
    int gen;
    Builder(size_t cap_):cap(cap_),mask(cap_-1),key(cap_),val(cap_),stamp(cap_,0),gen(0){}
    static inline unsigned long long hs(unsigned long long x){
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    inline void reset(){ gen++; slots.clear(); }
    inline void add(unsigned long long k,int v){
        size_t h=(size_t)hs(k)&mask;
        while(stamp[h]==gen){
            if(key[h]==k){ if(v>val[h]) val[h]=v; return; }
            h=(h+1)&mask;
        }
        stamp[h]=gen; key[h]=k; val[h]=v; slots.push_back((int)h);
    }
};
int main(){
    int R,C,K;
    if(scanf("%d %d %d",&R,&C,&K)!=3) return 0;
    vector<string> g(R);
    char buf[256];
    for(int i=0;i<R;i++){ if(scanf("%s",buf)!=1) return 0; g[i]=buf; }
    if(C>R){
        vector<string> t(C,string(R,'#'));
        for(int i=0;i<R;i++) for(int j=0;j<C;j++) t[j][i]=g[i][j];
        g=t; swap(R,C);
    }
    // now width C = min(original dims) <= 6, rows R <= 20
    int m=C;
    int plugBits=2*(m+1);
    int typeShift=plugBits;
    int typeBits=2*m;
    int ulShift=typeShift+typeBits;
    int usedShift=ulShift+2;
    int doneShift=usedShift+4;
    unsigned long long plugMask=(1ULL<<plugBits)-1;
    unsigned long long typeMask=(1ULL<<typeBits)-1;
    auto getP=[](unsigned long long p,int idx){ return (int)((p>>(2*idx))&3ULL); };
    auto setP=[](unsigned long long p,int idx,int v){
        unsigned long long sh=2ULL*idx;
        return (p & ~(3ULL<<sh)) | ((unsigned long long)v<<sh);
    };
    auto findRight=[&](unsigned long long p,int openPos,int m)->int{
        int bal=1;
        for(int i=openPos+1;i<=m;i++){
            int t=getP(p,i);
            if(t==1) bal++;
            else if(t==2){ bal--; if(bal==0) return i; }
        }
        return -1;
    };
    auto findLeft=[&](unsigned long long p,int closePos)->int{
        int bal=1;
        for(int i=closePos-1;i>=0;i--){
            int t=getP(p,i);
            if(t==2) bal++;
            else if(t==1){ bal--; if(bal==0) return i; }
        }
        return -1;
    };
    Builder B(1u<<22);
    vector<pair<unsigned long long,int>> cur, nxt;
    cur.reserve(1<<18); nxt.reserve(1<<18);
    cur.push_back({0ULL,0});
    for(int r=0;r<R;r++){
        if(r>0){
            vector<pair<unsigned long long,int>> shifted;
            shifted.reserve(cur.size());
            for(auto &pr:cur){
                unsigned long long key=pr.first;
                unsigned long long p=key & plugMask;
                if(getP(p,m)!=0) continue;
                unsigned long long np=(p<<2)&plugMask;
                unsigned long long nk=(key & ~plugMask) | np;
                // reset ul (already zeroed at row end, defensive)
                nk &= ~(3ULL<<ulShift);
                shifted.push_back({nk,pr.second});
            }
            cur.swap(shifted);
        }
        for(int c=0;c<m;c++){
            B.reset();
            char ch=g[r][c];
            bool lastCol=(c==m-1), lastRow=(r==R-1);
            for(auto &pr:cur){
                unsigned long long key=pr.first;
                int sc=pr.second;
                unsigned long long p=key & plugMask;
                unsigned int types=(unsigned int)((key>>typeShift)&typeMask);
                int ul=(int)((key>>ulShift)&3ULL);
                int used=(int)((key>>usedShift)&15ULL);
                int done=(int)((key>>doneShift)&1ULL);
                int pf1=getP(p,c);
                int pf2=getP(p,c+1);
                int leftType=(c>0)?(int)((types>>(2*(c-1)))&3u):0;
                int up=(int)((types>>(2*c))&3u);
                int upR=(c+1<m)?(int)((types>>(2*(c+1)))&3u):0;
                int upL=ul;
                int cntPath=(upL==1)+(up==1)+(upR==1)+(leftType==1);
                int cntTower=(upL==2)+(up==2)+(upR==2)+(leftType==2);
                unsigned int typesBase=types & ~(3u<<(2*c));
                int newUl=lastCol?0:up;
                auto addTrans=[&](unsigned long long np,int cellType,int nused,int ndone,int addScore){
                    unsigned int nt=typesBase | ((unsigned int)cellType<<(2*c));
                    unsigned long long nk=np | ((unsigned long long)nt<<typeShift)
                        | ((unsigned long long)newUl<<ulShift)
                        | ((unsigned long long)nused<<usedShift)
                        | ((unsigned long long)ndone<<doneShift);
                    B.add(nk, sc+addScore);
                };
                if(ch=='#'){
                    if(pf1==0 && pf2==0){
                        addTrans(p,0,used,done,0);
                    }
                    continue;
                }
                if(done){
                    if(pf1==0 && pf2==0){
                        addTrans(p,0,used,1,0); // obstacle
                        if(ch=='.' && used<K) addTrans(p,2,used+1,1,cntPath);
                    }
                    continue;
                }
                // non-path placements (only for '.' and '#' handled above)
                if(ch=='.' && pf1==0 && pf2==0){
                    addTrans(p,0,used,0,0); // obstacle
                    if(used<K) addTrans(p,2,used+1,0,cntPath); // tower
                }
                // path placement
                // chordless path: if an orthogonal neighbour (left/up) is already
                // a path cell, the shared edge MUST be used by the path.
                if(leftType==1 && pf1==0) continue;
                if(up==1 && pf2==0) continue;
                bool special=(ch=='S'||ch=='T');
                int deg=special?1:2;
                int inc=(pf1!=0)+(pf2!=0);
                if(inc>deg) continue;
                int outCnt=deg-inc;
                // allowed output masks: bit0 = down(slot c), bit1 = right(slot c+1)
                int downAllowed=!lastRow;
                int rightAllowed=!lastCol;
                for(int mask=0;mask<4;mask++){
                    int pc=(mask&1)+(mask&2?1:0);
                    if(pc!=outCnt) continue;
                    if((mask&1)&&!downAllowed) continue;
                    if((mask&2)&&!rightAllowed) continue;
                    unsigned long long np=p & ~(3ULL<<(2*c)) & ~(3ULL<<(2*(c+1)));
                    int ndone=0;
                    bool ok=true;
                    if(inc==0){
                        if(deg==2){
                            np=setP(np,c,1);
                            np=setP(np,c+1,2);
                        }else{
                            // special endpoint: type 3 independent plug
                            if(mask&1) np=setP(np,c,3);
                            if(mask&2) np=setP(np,c+1,3);
                        }
                    }else if(inc==1){
                        int posIn=(pf1!=0)?c:(c+1);
                        int t=(pf1!=0)?pf1:pf2;
                        if(deg==2){
                            if(mask&1) np=setP(np,c,t);
                            if(mask&2) np=setP(np,c+1,t);
                        }else{
                            // S/T consumes one plug, degree1
                            if(t==3){
                                if(np!=0) ok=false;
                                else ndone=1;
                            }else if(t==1){
                                int q=findRight(p,posIn,m);
                                if(q<0) ok=false;
                                else np=setP(np,q,3);
                            }else{ // t==2
                                int q=findLeft(p,posIn);
                                if(q<0) ok=false;
                                else np=setP(np,q,3);
                            }
                        }
                    }else{ // inc==2
                        if(pf1==1 && pf2==2) continue; // closes a cycle
                        if(pf1==1 && pf2==1){
                            int q=findRight(p,c+1,m);
                            if(q<0) ok=false; else np=setP(np,q,1);
                        }else if(pf1==2 && pf2==2){
                            int q=findLeft(p,c);
                            if(q<0) ok=false; else np=setP(np,q,2);
                        }else if(pf1==2 && pf2==1){
                            // just merge
                        }else if(pf1==3 && pf2==3){
                            if(np!=0) ok=false; else ndone=1;
                        }else{
                            int t,posB;
                            if(pf1==3){ t=pf2; posB=c+1; }
                            else if(pf2==3){ t=pf1; posB=c; }
                            else { ok=false; t=0; posB=0; }
                            if(ok){
                                if(t==1){
                                    int q=findRight(p,posB,m);
                                    if(q<0) ok=false; else np=setP(np,q,3);
                                }else if(t==2){
                                    int q=findLeft(p,posB);
                                    if(q<0) ok=false; else np=setP(np,q,3);
                                }else ok=false;
                            }
                        }
                    }
                    if(!ok) continue;
                    addTrans(np,1,used,ndone,cntTower);
                }
            }
            nxt.clear();
            nxt.reserve(B.slots.size());
            for(int h : B.slots){
                nxt.push_back({B.key[h], B.val[h]});
            }
            cur.swap(nxt);
        }
    }
    int ans=0;
    for(auto &pr:cur){
        unsigned long long key=pr.first;
        if(((key>>doneShift)&1ULL)==0) continue;
        if((key & plugMask)!=0) continue;
        if(pr.second>ans) ans=pr.second;
    }
    printf("%d\n",ans);
    return 0;
}
