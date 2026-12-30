#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static char buf[1<<25];
static int bufLen,bufPos;
static inline int gc(){ if(bufPos>=bufLen){ bufLen=(int)fread(buf,1,sizeof(buf),stdin); bufPos=0; if(bufLen<=0) return -1;} return buf[bufPos++]; }
static inline bool rdInt(int &out){ int c=gc(); if(c<0) return false; while(c<'0'||c>'9'){ if(c<0) return false; c=gc(); } int v=0; while(c>='0'&&c<='9'){ v=v*10+(c-'0'); c=gc(); } out=v; return true; }
static const int MAXC=100001;
static int cand[1<<20], cnt[1<<20];
static int sz;
static void build(int node,int l,int r,const vector<int>&a){
    if(l==r){ cand[node]=a[l]; cnt[node]=1; return; }
    int m=(l+r)>>1;
    build(node<<1,l,m,a); build(node<<1|1,m+1,r,a);
    int x=cand[node<<1], y=cand[node<<1|1];
    if(x==y){ cand[node]=x; cnt[node]=cnt[node<<1]+cnt[node<<1|1]; }
    else if(cnt[node<<1]>cnt[node<<1|1]){ cand[node]=x; cnt[node]=cnt[node<<1]-cnt[node<<1|1]; }
    else { cand[node]=y; cnt[node]=cnt[node<<1|1]-cnt[node<<1]; }
}
static void query(int node,int l,int r,int ql,int qr,int &bc,int &bn){
    if(qr<l||r<ql){ bc=-1; bn=0; return; }
    if(ql<=l&&r<=qr){ bc=cand[node]; bn=cnt[node]; return; }
    int m=(l+r)>>1; int c1,n1,c2,n2;
    query(node<<1,l,m,ql,qr,c1,n1); query(node<<1|1,m+1,r,ql,qr,c2,n2);
    if(n1==0){ bc=c2; bn=n2; return; }
    if(n2==0){ bc=c1; bn=n1; return; }
    if(c1==c2){ bc=c1; bn=n1+n2; }
    else if(n1>n2){ bc=c1; bn=n1-n2; }
    else { bc=c2; bn=n2-n1; }
}
int main(){
    int n,c; if(!rdInt(n)) return 0; rdInt(c);
    vector<int> a(n+1);
    for(int i=1;i<=n;i++) rdInt(a[i]);
    vector<vector<int>> pos(c+1);
    for(int i=1;i<=n;i++) pos[a[i]].push_back(i);
    sz=4*(n+2);
    build(1,1,n,a);
    int m; rdInt(m);
    vector<int> out;
    for(int q=0;q<m;q++){
        int l,r; rdInt(l); rdInt(r);
        int bc,bn; query(1,1,n,l,r,bc,bn);
        int occ=0;
        if(bc>=0 && bc<=c && !pos[bc].empty()){
            occ = (int)(upper_bound(pos[bc].begin(),pos[bc].end(),r) - lower_bound(pos[bc].begin(),pos[bc].end(),l));
        }
        if(2*occ > (r-l+1)){
            printf("yes %d\n", bc);
        } else printf("no\n");
    }
    return 0;
}
