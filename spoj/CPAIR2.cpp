#include <bits/stdc++.h>
using namespace std;
static int A[50005];
static int rk[50005];
static int lo_[50005], hi_[50005];
static long long fen[50005];
static long long qs[50005];
static int uv[50005];
struct Q{int l,r,id;};
static Q qq[50005];
int D;
static inline void upd(int i,int d){ for(i++; i<=D; i+=i&-i) fen[i]+=d; }
static inline long long pre(int k){ long long s=0; for(; k>0; k-=k&-k) s+=fen[k]; return s; }
int main(){
    static char buf[1<<22];
    size_t len=fread(buf,1,sizeof(buf)-1,stdin); buf[len]=0;
    vector<int> vals; vals.reserve(150005);
    int i=0;
    while(buf[i]){
        while(buf[i] && (buf[i]<'0'||buf[i]>'9') && buf[i]!='-') i++;
        if(!buf[i]) break;
        int sgn=1; if(buf[i]=='-'){sgn=-1;i++;}
        long long x=0; while(buf[i]>='0'&&buf[i]<='9'){ x=x*10+(buf[i]-'0'); i++; }
        vals.push_back((int)(sgn*x));
    }
    if((int)vals.size()<3) return 0;
    int n=vals[0], m=vals[1]; long long K=vals[2];
    for(int j=0;j<n;j++) A[j]=vals[3+j];
    int p=3+n;
    for(int j=0;j<m;j++){
        int l=vals[p]-1, r=vals[p+1]-1; p+=2;
        if(l<0)l=0; if(r>n-1)r=n-1; if(l>r) swap(l,r);
        qq[j].l=l; qq[j].r=r; qq[j].id=j;
    }
    // compress
    vector<int> u(A,A+n); sort(u.begin(),u.end()); u.erase(unique(u.begin(),u.end()),u.end());
    D=(int)u.size();
    for(int j=0;j<n;j++) rk[j]=lower_bound(u.begin(),u.end(),A[j])-u.begin();
    for(int j=0;j<n;j++){
        long long v=A[j];
        lo_[j]=(int)(upper_bound(u.begin(),u.end(),(int)min(1000000000LL, v-K))-u.begin()); // values <= v-K
        hi_[j]=(int)(upper_bound(u.begin(),u.end(),(int)min(1000000000LL, v+K-1))-u.begin()); // values <= v+K-1
    }
    int bs=max(1,(int)(n/sqrt(max(1,m))));
    sort(qq,qq+m,[&](const Q&a,const Q&b){
        int ba=a.l/bs, bb=b.l/bs;
        if(ba!=bb) return ba<bb;
        return (ba&1)? (a.r>b.r) : (a.r<b.r);
    });
    int cl=0, cr=-1, tot=0; long long cur=0;
    for(int t=0;t<m;t++){
        int l=qq[t].l, r=qq[t].r;
        while(cr<r){ ++cr; int g=tot-(int)(pre(hi_[cr])-pre(lo_[cr])); cur+=g; tot++; upd(rk[cr],1); }
        while(cr>r){ int g=tot-(int)(pre(hi_[cr])-pre(lo_[cr])); upd(rk[cr],-1); tot--; cur-=g; --cr; }
        while(cl<l){ int g=tot-(int)(pre(hi_[cl])-pre(lo_[cl])); upd(rk[cl],-1); tot--; cur-=g; ++cl; }
        while(cl>l){ --cl; int g=tot-(int)(pre(hi_[cl])-pre(lo_[cl])); cur+=g; tot++; upd(rk[cl],1); }
        qs[qq[t].id]=cur;
    }
    for(int j=0;j<m;j++) printf("%lld\n", qs[j]);
    return 0;
}
