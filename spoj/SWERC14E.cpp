#include <bits/stdc++.h>
using namespace std;
static char g[12][12];
int main(){
    int n,w,h,L;
    if(scanf("%d %d %d %d",&n,&w,&h,&L)!=4) return 0;
    for(int r=0;r<h;r++){ char s[64]; scanf("%s",s); for(int c=0;c<w;c++) g[r][c]=s[c]; }
    int pr[4],pc[4],tr=-1,tc=-1;
    for(int i=0;i<4;i++){pr[i]=-1;pc[i]=-1;}
    for(int r=0;r<h;r++)for(int c=0;c<w;c++){
        char ch=g[r][c];
        if(ch=='X'){tr=r;tc=c;}
        else if(ch>='1'&&ch<='4'){int id=ch-'1'; pr[id]=r; pc[id]=c;}
    }
    if(pr[0]==tr&&pc[0]==tc){ puts("0"); return 0; }
    static bool wallc[200];
    for(int r=0;r<h;r++)for(int c=0;c<w;c++) wallc[r*w+c]=(g[r][c]=='W');
    unsigned start=0;
    for(int i=0;i<n;i++) start |= (unsigned)(pr[i]*w+pc[i])<<(7*i);
    // visited bitset over 2^(7*n) states (n<=4 -> up to 2^28 bits = 33MB)
    size_t NB = (size_t)1<<(7*n);
    vector<uint64_t> seen((NB+63)/64, 0);
    auto testSet=[&](unsigned s)->bool{
        uint64_t &word = seen[s>>6];
        uint64_t bit = 1ULL<<(s&63);
        if(word & bit) return true;
        word |= bit; return false;
    };
    testSet(start);
    vector<unsigned> cur, nxt;
    cur.push_back(start);
    int R[4],C[4];
    const int dr[4]={0,0,1,-1}, dc[4]={1,-1,0,0};
    for(int d=1;d<=L;d++){
        nxt.clear();
        for(size_t k=0;k<cur.size();k++){
            unsigned s=cur[k];
            uint64_t lo=0,hi=0;
            for(int i=0;i<n;i++){
                int id=(int)((s>>(7*i))&127u);
                R[i]=id/w; C[i]=id%w;
                if(id<64) lo|=1ULL<<id; else hi|=1ULL<<(id-64);
            }
            for(int i=0;i<n;i++){
                for(int dir=0;dir<4;dir++){
                    int r=R[i], c=C[i];
                    int nr=r, nc=c;
                    while(true){
                        int nr2=nr+dr[dir], nc2=nc+dc[dir];
                        if(nr2<0||nr2>=h||nc2<0||nc2>=w) break;
                        int id2=nr2*w+nc2;
                        if(wallc[id2]) break;
                        bool occ = (id2<64)? ((lo>>id2)&1) : ((hi>>(id2-64))&1);
                        if(occ) break;
                        nr=nr2; nc=nc2;
                    }
                    if(nr==r&&nc==c) continue;
                    if(i==0 && nr==tr && nc==tc){ printf("%d\n",d); return 0; }
                    unsigned ns = s + ((unsigned)(nr*w+nc) - (unsigned)(r*w+c)) * (1u<<(7*i));
                    if(!testSet(ns)) nxt.push_back(ns);
                }
            }
        }
        cur.swap(nxt);
        if(cur.empty()) break;
    }
    puts("NO SOLUTION");
    return 0;
}
