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
static vector<int> par, sz, rel;
static int find(int x){
    if(par[x]==x) return x;
    int p=par[x];
    int r=find(p);
    rel[x]=(rel[x]+rel[p])%3;
    par[x]=r;
    return r;
}
int main(){
    int T=readInt();
    string out;
    while(T--){
        int n=readInt(), k=readInt();
        par.resize(n+1); sz.assign(n+1,1); rel.assign(n+1,0);
        for(int i=1;i<=n;i++) par[i]=i;
        int bad=0;
        for(int qi=0;qi<k;qi++){
            int D=readInt(), x=readInt(), y=readInt();
            if(x<1 || x>n || y<1 || y>n){ bad++; continue; }
            if(D==2 && x==y){ bad++; continue; }
            int rx=find(x), ry=find(y);
            int px=rel[x], py=rel[y];
            if(rx==ry){
                int diff=(px-py)%3; if(diff<0) diff+=3;
                int need = (D==1)?0:1;
                if(diff!=need) bad++;
            } else {
                int need = (D==1)?0:1;
                // attach smaller to larger
                if(sz[rx] < sz[ry]){
                    // par[rx]=ry ; kind[rx]-kind[ry] = need + py - px
                    int v=(need + py - px)%3; if(v<0) v+=3;
                    par[rx]=ry; rel[rx]=v; sz[ry]+=sz[rx];
                } else {
                    // par[ry]=rx ; kind[ry]-kind[rx] = px - py - need
                    int v=(px - py - need)%3; if(v<0) v+=3;
                    par[ry]=rx; rel[ry]=v; sz[rx]+=sz[ry];
                }
            }
        }
        out += to_string(bad); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
