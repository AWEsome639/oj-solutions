#include <bits/stdc++.h>
using namespace std;
static int cv(char x){ return x=='J'?0:x=='O'?1:2; }
int N,Q;
vector<int> A,B,Cv,T;
int leafMask(int i,int c){
    int a=A[i], b=B[i], c0=Cv[i];
    int da=(a-c0+3)%3, db=(b-c0+3)%3, dt=(c-c0+3)%3;
    int mask=0;
    for(int al=0;al<3;al++) for(int be=0;be<3;be++){
        if(((al*da+be*db)%3)==dt) mask |= 1<<(al*3+be);
    }
    return mask;
}
vector<int> seg, tag;
vector<array<int,3>> pre;
void build(int node,int l,int r){
    tag[node]=-1;
    if(l==r){
        for(int c=0;c<3;c++) pre[node][c]=leafMask(l,c);
        seg[node]=pre[node][T[l]];
        return;
    }
    int mid=(l+r)/2;
    build(node*2,l,mid); build(node*2+1,mid+1,r);
    for(int c=0;c<3;c++) pre[node][c]=pre[node*2][c]&pre[node*2+1][c];
    seg[node]=seg[node*2]&seg[node*2+1];
}
void apply(int node,int c){ seg[node]=pre[node][c]; tag[node]=c; }
void pushdown(int node){
    if(tag[node]>=0){ apply(node*2,tag[node]); apply(node*2+1,tag[node]); tag[node]=-1; }
}
void update(int node,int l,int r,int ql,int qr,int c){
    if(ql<=l&&r<=qr){ apply(node,c); return; }
    pushdown(node);
    int mid=(l+r)/2;
    if(ql<=mid) update(node*2,l,mid,ql,qr,c);
    if(qr>mid) update(node*2+1,mid+1,r,ql,qr,c);
    seg[node]=seg[node*2]&seg[node*2+1];
}
int main(){
    scanf("%d",&N);
    A.resize(N);B.resize(N);Cv.resize(N);T.resize(N);
    static char buf[200005];
    scanf("%s",buf); for(int i=0;i<N;i++) A[i]=cv(buf[i]);
    scanf("%s",buf); for(int i=0;i<N;i++) B[i]=cv(buf[i]);
    scanf("%s",buf); for(int i=0;i<N;i++) Cv[i]=cv(buf[i]);
    scanf("%d",&Q);
    scanf("%s",buf); for(int i=0;i<N;i++) T[i]=cv(buf[i]);
    seg.assign(4*N+5,0); tag.assign(4*N+5,-1); pre.resize(4*N+5);
    build(1,0,N-1);
    printf("%s\n", seg[1]?"Yes":"No");
    while(Q--){
        int l,r; char ch[4]; scanf("%d%d%s",&l,&r,ch);
        l--;r--;
        update(1,0,N-1,l,r,cv(ch[0]));
        printf("%s\n", seg[1]?"Yes":"No");
    }
    return 0;
}
// Time: O((N+Q) log N), Memory: O(N)
