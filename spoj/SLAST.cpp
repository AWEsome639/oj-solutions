#include <bits/stdc++.h>
using namespace std;

static int n;                 /* text length */
static char *txt;             /* 0-based digits */

/* ---------- suffix array (doubling + std::sort) ---------- */
static vector<int> SA, RK;

static void buildSA(){
    SA.resize(n); RK.resize(n);
    vector<int> tmp(n);
    for(int i=0;i<n;i++){ SA[i]=i; RK[i]=txt[i]-'0'; }
    for(int k=1;;k<<=1){
        /* compare by (rank[i], rank[i+k]) */
        int kk=k;
        auto cmp=[&](int a,int b){
            if(RK[a]!=RK[b]) return RK[a]<RK[b];
            int ra = (a+kk<n)? RK[a+kk] : -1;
            int rb = (b+kk<n)? RK[b+kk] : -1;
            return ra<rb;
        };
        sort(SA.begin(),SA.end(),cmp);
        tmp[SA[0]]=0;
        for(int i=1;i<n;i++) tmp[SA[i]]=tmp[SA[i-1]]+(cmp(SA[i-1],SA[i])?1:0);
        RK.swap(tmp);
        if(RK[SA[n-1]]==n-1) break;
        if(k>n) break;
    }
}

/* ---------- persistent segment tree over values, versions by SA position ---------- */
struct Nd { int l,r,c; };
static vector<Nd> st;

static int newNode(int l,int r,int c){ Nd t; t.l=l; t.r=r; t.c=c; st.push_back(t); return (int)st.size()-1; }

static int buildEmpty(int l,int r){
    int id=newNode(-1,-1,0);
    if(l<r){ int m=(l+r)>>1; int a=buildEmpty(l,m), b=buildEmpty(m+1,r); st[id].l=a; st[id].r=b; }
    return id;
}

static int update(int prev,int l,int r,int pos){
    int id=newNode(st[prev].l,st[prev].r,st[prev].c+1);
    if(l<r){
        int m=(l+r)>>1;
        if(pos<=m){ int ch=update(st[prev].l,l,m,pos); st[id].l=ch; }
        else      { int ch=update(st[prev].r,m+1,r,pos); st[id].r=ch; }
    }
    return id;
}

/* count of values <= x in (version R minus version L), domain [l,r] */
static long long countLeq(int rootR,int rootL,int l,int r,int x){
    if(x<l) return 0;
    if(x>=r) return (long long)st[rootR].c-st[rootL].c;
    int a = st[rootR].l, b = st[rootL].l;
    int m=(l+r)>>1;
    if(x<=m) return countLeq(a,b,l,m,x);
    long long fullLeft = (long long)st[a].c - st[b].c;
    return fullLeft + countLeq(st[rootR].r,st[rootL].r,m+1,r,x);
}

int main(){
    if(scanf("%d",&n)!=1) return 0;
    static char buf[200005];
    scanf("%s",buf);
    txt=buf;
    if((int)strlen(txt)!=n){ /* tolerate wrapped input */
        int have=strlen(txt);
        while(have<n){ scanf("%s",buf+have); have=strlen(buf); }
        txt=buf;
    }
    buildSA();
    /* sparse table for range-min over SA (first occurrence start) */
    int lg=1; while((1<<lg)<=n) lg++;
    vector<vector<int> > sp(lg, vector<int>(n));
    for(int i=0;i<n;i++) sp[0][i]=SA[i];
    for(int j=1;j<lg;j++)
        for(int i=0;i+(1<<j)<=n;i++) sp[j][i]=min(sp[j-1][i],sp[j-1][i+(1<<(j-1))]);

    /* persistent versions over SA positions: version i holds SA[0..i-1] */
    st.reserve((size_t)(n+2)*20+10);
    int rootEmpty = buildEmpty(0,n-1);
    vector<int> roots(n+1);
    roots[0]=rootEmpty;
    for(int i=0;i<n;i++) roots[i+1]=update(roots[i],0,n-1,SA[i]);

    int M; if(scanf("%d",&M)!=1) return 0;
    vector<int> Ls(n+2), Rs(n+2);     /* scratch: interval per prefix */
    string out; out.reserve((size_t)M*8);
    char pb[200005];
    for(int pi=0;pi<M;pi++){
        scanf("%s",pb);
        int L=strlen(pb);
        int l=0,r=n-1; long long ans=0; bool fail=false;
        int kk=0;
        for(int k=0;k<L;k++){
            int c=pb[k]-'0';
            int lo=l,hi=r+1;
            while(lo<hi){ int mid=(lo+hi)>>1; int ch=(SA[mid]+k<n)?(txt[SA[mid]+k]-'0'):-1; if(ch<c) lo=mid+1; else hi=mid; }
            int nl=lo;
            lo=nl; hi=r+1;
            while(lo<hi){ int mid=(lo+hi)>>1; int ch=(SA[mid]+k<n)?(txt[SA[mid]+k]-'0'):-1; if(ch<=c) lo=mid+1; else hi=mid; }
            int nr=lo-1;
            if(nl>nr){ fail=true; break; }
            l=nl; r=nr; kk=k+1;
            Ls[k]=l; Rs[k]=r;
        }
        if(fail){
            /* no full match: every start is tried */
            ans=n;
            for(int k=0;k<kk;k++) ans += (long long)(Rs[k]-Ls[k]+1);
        }else{
            int rl=Ls[L-1], rr=Rs[L-1];
            int len=rr-rl+1; int b2=0; while((1<<(b2+1))<=len) b2++;
            long long S=min(sp[b2][rl], sp[b2][rr-(1<<b2)+1]);  /* earliest occurrence start */
            ans=S;                     /* (S-1) starts before it, each costs >=1, plus lcp sum below */
            for(int k=0;k<L;k++){
                ans += countLeq(roots[Rs[k]+1],roots[Ls[k]],0,n-1,(int)S);
            }
        }
        char tmp2[24]; sprintf(tmp2,"%lld",ans);
        out += tmp2; out += '\n';
    }
    fputs(out.c_str(),stdout);
    return 0;
}
