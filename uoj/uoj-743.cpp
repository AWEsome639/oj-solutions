#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef long long i64;
static const int MOD = 998244353;
static const int INV2 = (MOD + 1) / 2;
// ---------- fast IO ----------
static char *ibuf; static size_t ipos=0, ilen=0;
static inline int gc(){ if(ipos>=ilen){ ilen=fread(ibuf,1,1<<20,stdin); ipos=0; if(!ilen) return -1;} return ibuf[ipos++]; }
static inline bool rInt(i64 &out){
    int c=gc(); while(c!=-1&&(c<'0'||c>'9')&&c!='-') c=gc(); if(c==-1) return false;
    bool neg=false; if(c=='-'){neg=true;c=gc();} u64 v=0;
    while(c>='0'&&c<='9'){ v=v*10+(u64)(c-'0'); c=gc(); }
    out = neg? -(i64)v : (i64)v; return true;
}
// ---------- 3-level power tables: inv2^e and 2^e, e < 2^60 ----------
static const int BS=20, TSZ=1<<20;
static int P1[TSZ], P2[TSZ], P3[TSZ];   // inv2^e
static int Q1[TSZ], Q2[TSZ], Q3[TSZ];   // 2^e
static void buildPow(){
    P1[0]=1; Q1[0]=1;
    for(int i=1;i<TSZ;i++){ P1[i]=(int)((i64)P1[i-1]*INV2%MOD); Q1[i]=(int)((i64)Q1[i-1]*2%MOD); }
    int bP=(int)((i64)P1[TSZ-1]*INV2%MOD), bQ=(int)((i64)Q1[TSZ-1]*2%MOD);
    P2[0]=1; Q2[0]=1;
    for(int i=1;i<TSZ;i++){ P2[i]=(int)((i64)P2[i-1]*bP%MOD); Q2[i]=(int)((i64)Q2[i-1]*bQ%MOD); }
    int cP=(int)((i64)P2[TSZ-1]*bP%MOD), cQ=(int)((i64)Q2[TSZ-1]*bQ%MOD);
    P3[0]=1; Q3[0]=1;
    for(int i=1;i<TSZ;i++){ P3[i]=(int)((i64)P3[i-1]*cP%MOD); Q3[i]=(int)((i64)Q3[i-1]*cQ%MOD); }
}
static inline int pInv2(u64 e){ return (int)((i64)P1[e&(TSZ-1)]*P2[(e>>20)&(TSZ-1)]%MOD*P3[(e>>40)&(TSZ-1)]%MOD); }
static inline int pPow2(u64 e){ return (int)((i64)Q1[e&(TSZ-1)]*Q2[(e>>20)&(TSZ-1)]%MOD*Q3[(e>>40)&(TSZ-1)]%MOD); }
int main(){
    ibuf=(char*)malloc(1<<20);
    buildPow();
    i64 test,T,seed;
    if(!rInt(test)) return 0; rInt(T); rInt(seed);
    string out; out.reserve(1<<16);
    u64 sd=(u64)seed;
    for(int Case=1;Case<=T;Case++){
        i64 n,q,x,kmax; rInt(n); rInt(q); rInt(x); rInt(kmax);
        vector<int> a(n+1);
        for(i64 i=1;i<=n;i++){ i64 v; rInt(v); v%=MOD; if(v<0) v+=MOD; a[i]=(int)v; }
        // A_k = M^k a  (integers mod MOD). d_k = A_{k+1} - 2 A_k. w_k = d_k[x]. u_k = w_k * inv2^{k+1}
        const i64 BUDGET = 150000000LL;
        i64 maxLevels = BUDGET/n; if(maxLevels>4000000) maxLevels=4000000;
        vector<int> A(a), B(n+1,0);
        vector<int> ansD; ansD.reserve(64);           // ans(k) for k = 0..simLimit
        ansD.push_back(a[x]);
        vector<int> uu; uu.reserve(64);               // u_k for k = 0..
        unordered_map<u64,i64> seen; seen.reserve(4096);
        i64 K=-1, p=-1, simLimit=0;
        for(i64 k=0;k<maxLevels;k++){
            for(i64 i=1;i<=n;i++){
                i64 j=(i+1)>>1;
                int v=A[j]+A[n+1-j]; if(v>=MOD) v-=MOD;
                B[i]=v;
            }
            i64 w=0; u64 h=1469598103934665603ULL;
            for(i64 i=1;i<=n;i++){
                int d=B[i]-(int)((i64)A[i]*2%MOD); if(d<0) d+=MOD;
                h^=(u64)d*1000003ULL+(u64)i; h*=1099511628211ULL;
                if(i==x) w=d;
            }
            swap(A,B);
            { int v=(int)((i64)w*pInv2((u64)(k+1))%MOD); uu.push_back(v); }
            ansD.push_back((int)((i64)A[x]*pInv2((u64)(k+1))%MOD));
            simLimit=k+1;
            auto it=seen.find(h);
            if(it!=seen.end()){ K=it->second; p=simLimit-K; break; }
            seen[h]=simLimit;
            if(simLimit>=kmax) break;
        }
        bool okPer=(K>=0 && p>0);
        int ansK=0, Tok=0, pre_u=0, qp=1, inv1q=1;
        vector<int> pre;
        if(okPer){
            pre.assign((size_t)p+1,0);
            for(i64 s=0;s<p;s++){ pre[(size_t)s+1]=(int)((pre[(size_t)s]+(i64)uu[(size_t)(K+s)])%MOD); }
            Tok=pre[(size_t)p];
            qp=pInv2((u64)p);
            ansK=ansD[(size_t)K];
            i64 den=(1-qp+MOD)%MOD; i64 e=MOD-2,b=den,res=1; while(e){ if(e&1) res=res*b%MOD; b=b*b%MOD; e>>=1;} inv1q=(int)res;
        }
        // queries
        u64 acc=0, kmaxu=(u64)kmax;
        size_t fsz=ansD.size();
        for(i64 i=1;i<=q;i++){
            sd^=(sd<<13); sd^=(sd>>7); sd^=(sd<<17);
            u64 k = sd % kmaxu;
            int ans;
            if((size_t)k<fsz) ans=ansD[(size_t)k];
            else if(okPer){
                u64 t=k-(u64)K; u64 aa=t/(u64)p, rr=t%(u64)p;
                int qa=pInv2((u64)p*aa);
                i64 g=(i64)((1-qa+MOD)%MOD)*inv1q%MOD;
                i64 val=(ansK+(i64)Tok*g+(i64)qa*pre[(size_t)rr])%MOD;
                ans=(int)val;
            } else ans=ansD[fsz-1];
            acc ^= (u64)((u64)ans*(u64)i);
        }
        char tmp[32]; int len=snprintf(tmp,sizeof(tmp),"%llu\n",acc); out.append(tmp,len);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
