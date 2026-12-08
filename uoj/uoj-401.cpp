#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <numeric>
#include <cstdint>
#include <tuple>
#include <array>
#include <functional>
#include <climits>
#include <algorithm>

typedef long long ll;
typedef unsigned long long ull;
static const int MOD = 998244353;

/* ---------- fast input ---------- */
static char *ibuf; static size_t ipos=0, ilen=0;
static void initRead(){
    ilen = 1u<<22; ibuf = (char*)malloc(ilen); ilen = fread(ibuf,1,ilen,stdin); ipos = 0;
}
static inline int readInt(){
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9') && ibuf[ipos]!='-') ipos++;
    if(ipos>=ilen) return -1;
    int sgn=1;
    if(ibuf[ipos]=='-'){sgn=-1;ipos++;}
    int x=0;
    while(ipos<ilen && ibuf[ipos]>='0'&&ibuf[ipos]<='9'){ x = x*10 + (ibuf[ipos]-'0'); ipos++; }
    return x*sgn;
}

/* N[c] = number of valid value-assignments at a node with c children.
   N[0]=1, N[1]=2,
   N[n] = (3-n)*N[n-1] + sum_{k=1}^{n-1} (k-1)*N[k]*N[n-k]   (mod p) */
static std::vector<int> Ntab;
static void buildN(int maxc){
    Ntab.assign((size_t)maxc+1, 0);
    if(maxc>=0) Ntab[0]=1;
    if(maxc>=1) Ntab[1]=2;
    static const int INV2 = (MOD+1)/2;
    for(int n=2;n<=maxc;n++){
        int half = (n-1)>>1;
        ull acc=0; ll s=0; int cnt=0;
        for(int k=1;k<=half;k++){
            acc += (ull)Ntab[k]*(ull)Ntab[n-k];
            if(++cnt==8){ s += (ll)(acc%MOD); acc=0; cnt=0; if(s>=(ll)MOD*MOD) s%=MOD; }
        }
        s = (s + (ll)(acc%MOD))%MOD;
        ll Tconv = (2*s)%MOD;
        if((n&1)==0){ ll m=Ntab[n>>1]; Tconv = (Tconv + m*m)%MOD; }
        ll S = (ll)(n-2)%MOD * INV2 % MOD * Tconv % MOD;
        ll term = (ll)((3-n)%MOD+MOD)%MOD * (ll)Ntab[n-1] % MOD;
        Ntab[n] = (int)((term + S)%MOD);
    }
}

int main(){
    initRead();
    int T = readInt(); if(T<0) return 0;
    int n = readInt(); if(n<0) return 0;
    std::vector<int> all((size_t)T*(size_t)n);
    for(size_t i=0;i<all.size();i++){ int v=readInt(); all[i]=(v<0?0:v); }
    std::vector<int> startp(n), par(n), head(n), nxt(n);
    std::vector<char> valid(T,1);
    std::vector<std::vector<int> > cnts(T);
    int maxdeg=0;
    std::vector<int> st; st.reserve(n);
    for(int t=0;t<T;t++){
        const int *L = &all[(size_t)t*(size_t)n];
        bool ok=true;
        for(int i=0;i<n;i++){
            int l=L[i];
            if(l<1 || l>i+1){ ok=false; break; }
            startp[i]=i-l+1;
        }
        if(ok && startp[n-1]!=0) ok=false;   /* L[n]=n required */
        if(!ok){ valid[t]=0; continue; }
        st.clear();
        for(int i=n-1;i>=0;i--){
            while(!st.empty() && startp[st.back()] > startp[i]) st.pop_back();
            par[i] = st.empty()? -1 : st.back();
            st.push_back(i);
        }
        for(int i=0;i<n;i++){ head[i]=-1; nxt[i]=-1; }
        for(int i=n-1;i>=0;i--){ int p=par[i]; if(p>=0){ nxt[i]=head[p]; head[p]=i; } }
        std::vector<int> cv; cv.reserve(n);
        for(int i=0;i<n;i++){
            int c=0, prev=startp[i]-1;
            for(int j=head[i]; j!=-1; j=nxt[j]){
                if(startp[j]!=prev+1){ ok=false; break; }
                prev=j; c++;
            }
            if(!ok) break;
            if(prev!=i-1){ ok=false; break; }
            cv.push_back(c);
            if(c>maxdeg) maxdeg=c;
        }
        if(ok) cnts[t].swap(cv); else valid[t]=0;
    }
    if(maxdeg>1) buildN(maxdeg);
    else { Ntab.assign(2,0); Ntab[0]=1; Ntab[1]=2; }

    std::string buf; buf.reserve(16*(size_t)T+16); char tmp[16];
    for(int t=0;t<T;t++){
        ll r;
        if(!valid[t]) r=0;
        else{
            r=1;
            for(size_t k=0;k<cnts[t].size();k++){
                r = r*(ll)Ntab[cnts[t][k]]%MOD;
                if(r==0) break;
            }
        }
        int len=snprintf(tmp,sizeof(tmp),"%lld\n",r);
        buf.append(tmp,(size_t)len);
    }
    fwrite(buf.data(),1,buf.size(),stdout);
    return 0;
}
