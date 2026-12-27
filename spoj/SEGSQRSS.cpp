#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
struct SegTree{
    int n;
    vector<i128> sum, sq;
    vector<long long> addv, setv;
    vector<char> hasset;
    SegTree(const vector<long long>& a){
        n=(int)a.size()-1;
        sum.assign(4*n+4,0); sq.assign(4*n+4,0);
        addv.assign(4*n+4,0); setv.assign(4*n+4,0); hasset.assign(4*n+4,0);
        build(1,1,n,a);
    }
    void build(int p,int l,int r,const vector<long long>& a){
        if(l==r){ sum[p]=a[l]; sq[p]=(i128)a[l]*a[l]; return; }
        int m=(l+r)>>1;
        build(p<<1,l,m,a); build(p<<1|1,m+1,r,a);
        pull(p);
    }
    void pull(int p){ sum[p]=sum[p<<1]+sum[p<<1|1]; sq[p]=sq[p<<1]+sq[p<<1|1]; }
    void applySet(int p,int l,int r,long long x){
        sum[p]=(i128)x*(r-l+1);
        sq[p]=(i128)x*x*(r-l+1);
        hasset[p]=1; setv[p]=x; addv[p]=0;
    }
    void applyAdd(int p,int l,int r,long long x){
        i128 len=r-l+1;
        sq[p] += 2*(i128)x*sum[p] + (i128)x*x*len;
        sum[p] += (i128)x*len;
        if(hasset[p]) setv[p]+=x;
        else addv[p]+=x;
    }
    void push(int p,int l,int r){
        if(l==r) return;
        int m=(l+r)>>1;
        if(hasset[p]){
            applySet(p<<1,l,m,setv[p]); applySet(p<<1|1,m+1,r,setv[p]);
            hasset[p]=0;
        }
        if(addv[p]!=0){
            applyAdd(p<<1,l,m,addv[p]); applyAdd(p<<1|1,m+1,r,addv[p]);
            addv[p]=0;
        }
    }
    void rangeSet(int p,int l,int r,int ql,int qr,long long x){
        if(ql<=l && r<=qr){ applySet(p,l,r,x); return; }
        push(p,l,r);
        int m=(l+r)>>1;
        if(ql<=m) rangeSet(p<<1,l,m,ql,qr,x);
        if(qr>m) rangeSet(p<<1|1,m+1,r,ql,qr,x);
        pull(p);
    }
    void rangeAdd(int p,int l,int r,int ql,int qr,long long x){
        if(ql<=l && r<=qr){ applyAdd(p,l,r,x); return; }
        push(p,l,r);
        int m=(l+r)>>1;
        if(ql<=m) rangeAdd(p<<1,l,m,ql,qr,x);
        if(qr>m) rangeAdd(p<<1|1,m+1,r,ql,qr,x);
        pull(p);
    }
    i128 rangeQuery(int p,int l,int r,int ql,int qr){
        if(ql<=l && r<=qr) return sq[p];
        push(p,l,r);
        int m=(l+r)>>1;
        i128 res=0;
        if(ql<=m) res+=rangeQuery(p<<1,l,m,ql,qr);
        if(qr>m) res+=rangeQuery(p<<1|1,m+1,r,ql,qr);
        return res;
    }
};
string toString(i128 x){
    if(x==0) return "0";
    bool neg=false;
    if(x<0){ neg=true; x=-x; }
    string s;
    while(x>0){ s.push_back('0'+(int)(x%10)); x/=10; }
    if(neg) s.push_back('-');
    reverse(s.begin(),s.end());
    return s;
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int N,Q;
        scanf("%d %d",&N,&Q);
        vector<long long> a(N+1);
        for(int i=1;i<=N;i++) scanf("%lld",&a[i]);
        SegTree st(a);
        string out;
        out.reserve(4096);
        out += "Case " + to_string(tc) + ":\n";
        for(int qi=0;qi<Q;qi++){
            int type, l, r;
            scanf("%d %d %d",&type,&l,&r);
            if(type==2){
                out += toString(st.rangeQuery(1,1,N,l,r));
                out += '\n';
            } else {
                long long x; scanf("%lld",&x);
                if(type==1) st.rangeAdd(1,1,N,l,r,x);
                else st.rangeSet(1,1,N,l,r,x);
            }
        }
        fputs(out.c_str(), stdout);
    }
    return 0;
}
