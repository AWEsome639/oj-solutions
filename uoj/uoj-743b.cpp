// UOJ #743 【ZJOI2022】面条 —— 周期闭式解（b 版：禁止静默 clamp）
//
// 结构（本轮修正后的精确版，M 为整数化算子 A_{k+1}[i] = A_k[⌈i/2⌉] + A_k[n+1-⌈i/2⌉]）：
//   答案 g(k) = A_k[x]·2^{-k}
//   D_k = A_{k+1} - 2·A_k  ⇒  D_{k+p} = D_k  (k ≥ K)
//       m = n / 2^{v₂(n)}（奇数部分）, p = ord₂(m), K = v₂(n) + 1
//   g(k) = g(K) + Tok·(1-q^a)/(1-q) + q^a·pre[r],  q = 2^{-p},  k-K = a·p + r
//
// 硬规矩（本轮核心）：层数预算不足时 —— 一律 abort() + stderr，绝不输出"格式对的错答案"。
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
// ---------- 3-level power table for inv2^e, e < 2^60 ----------
static const int SH=20, TSZ=1<<20;
static int P1[TSZ], P2[TSZ], P3[TSZ];
static void buildPow(){
    P1[0]=1;
    for(int i=1;i<TSZ;i++) P1[i]=(int)((i64)P1[i-1]*INV2%MOD);
    int bP=(int)((i64)P1[TSZ-1]*INV2%MOD);
    P2[0]=1;
    for(int i=1;i<TSZ;i++) P2[i]=(int)((i64)P2[i-1]*bP%MOD);
    int cP=(int)((i64)P2[TSZ-1]*bP%MOD);
    P3[0]=1;
    for(int i=1;i<TSZ;i++) P3[i]=(int)((i64)P3[i-1]*cP%MOD);
}
static inline int pInv2(u64 e){ return (int)((i64)P1[e&(TSZ-1)]*P2[(e>>SH)&(TSZ-1)]%MOD*P3[(e>>(2*SH))&(TSZ-1)]%MOD); }
// ---------- ord₂(m)，m 为奇数 ----------
static i64 gcd64(i64 a,i64 b){ while(b){ i64 t=a%b; a=b; b=t; } return a; }
static int ord2Of(int m){
    if(m==1) return 1;
    vector<pair<int,int>> f;
    int t=m;
    for(int d=2; (i64)d*d<=t; d+=(d==2?1:2)){
        if(t%d==0){ int e=0; while(t%d==0){ t/=d; e++; } f.push_back({d,e}); }
    }
    if(t>1) f.push_back({t,1});
    i64 ord=1;
    for(auto &pr:f){
        int q=pr.first, e=pr.second;
        i64 o=1, v=2%q; while(v!=1){ v=v*2%q; o++; }
        for(int i=1;i<e;i++) o*=q;
        ord = ord/gcd64(ord,o)*o;
    }
    vector<int> pf;
    { i64 x=ord; for(i64 d=2; d*d<=x; d+=(d==2?1:2)){ if(x%d==0){ pf.push_back((int)d); while(x%d==0) x/=d; } } if(x>1) pf.push_back((int)x); }
    for(int r:pf){
        while(ord%r==0){
            i64 tryo=ord/r, res=1, x=2%m, e=tryo;
            while(e){ if(e&1) res=res*x%m; x=x*x%m; e>>=1; }
            if(res==1) ord=tryo; else break;
        }
    }
    return (int)ord;
}
int main(){
    ibuf=(char*)malloc(1<<20);
    buildPow();
    i64 test,T,seed;
    if(!rInt(test)) return 0; rInt(T); rInt(seed);
    string out; out.reserve(1<<16);
    u64 sd=(u64)seed;
    for(i64 Case=1;Case<=T;Case++){
        i64 n,q,x,kmax; if(!rInt(n)) break; rInt(q); rInt(x); rInt(kmax);
        vector<int> a(n+1);
        for(i64 i=1;i<=n;i++){ i64 v; rInt(v); v%=MOD; if(v<0) v+=MOD; a[i]=(int)v; }
        if(kmax<=0){ fprintf(stderr,"[uoj743b] bad k_max=%lld n=%lld\n",(long long)kmax,(long long)n); abort(); }
        // ---- 结构参数：数学给出 p 与 K，不靠哈希探测 ----
        i64 v2n=0; { i64 t=n; while((t&1)==0){ t>>=1; v2n++; } }
        i64 m = n >> v2n;
        i64 p = ord2Of((int)m);
        i64 K = v2n + 1;                  // D_k 从 k=K 起以 p 为周期
        const i64 BUDGET = 150000000LL;   // cell 预算
        i64 maxLevels = BUDGET/n; if(maxLevels>4000000) maxLevels=4000000;
        bool directOnly = (kmax < K + p); // 所有询问可直接查表
        i64 simEnd = directOnly ? (kmax+1) : (K + p + 3);   // +3：闭式/直推 重叠互验
        if(simEnd > maxLevels){
            fprintf(stderr,
                "[uoj743b] BUDGET INSUFFICIENT (refusing to answer): n=%lld m=%lld v2=%lld "
                "p=ord2(m)=%lld K=v2+1=%lld layers_needed=%lld budget_layers=%lld "
                "cells_needed=%lld cells_budget=%lld k_max=%lld\n",
                (long long)n,(long long)m,(long long)v2n,(long long)p,(long long)K,
                (long long)simEnd,(long long)maxLevels,
                (long long)(simEnd*(i64)n),(long long)BUDGET,(long long)kmax);
            abort();
        }
        // ---- 顺推 A_0..A_simEnd ----
        vector<int> A(a), B(n+1,0);
        vector<int> ansD; ansD.reserve((size_t)simEnd+4);
        ansD.push_back(a[x]);
        vector<int> uu((size_t)p+1, 0);
        int ansK=0, Tok=0, inv1q=0;
        i64 qp=pInv2((u64)p);
        bool havePeriod = !directOnly;
        for(i64 k=0;k<simEnd;k++){
            for(i64 i=1;i<=n;i++){ i64 j=(i+1)>>1; int v=A[j]+A[n+1-j]; if(v>=MOD) v-=MOD; B[i]=v; }
            if(havePeriod && k>=K && k-K<p){
                int d=B[x]-(int)((i64)A[x]*2%MOD); if(d<0) d+=MOD;
                uu[(size_t)(k-K)]=(int)((i64)d*pInv2((u64)(k+1))%MOD);
            }
            swap(A,B);
            ansD.push_back((int)((i64)A[x]*pInv2((u64)(k+1))%MOD));
        }
        int den=0;
        vector<int> pre;
        if(havePeriod){
            pre.assign((size_t)p+1,0);
            for(i64 s=0;s<p;s++) pre[(size_t)s+1]=(int)((pre[(size_t)s]+(i64)uu[(size_t)s])%MOD);
            Tok=pre[(size_t)p];
            ansK=ansD[(size_t)K];
            den=(int)((1-(i64)qp+MOD)%MOD);
            if(den!=0){ i64 e=MOD-2,b=den,res=1; while(e){ if(e&1) res=res*b%MOD; b=b*b%MOD; e>>=1;} inv1q=(int)res; }
            // ---- 自检：闭式 vs 直推，在重叠层（k ≥ K+p）必须逐层相等 ----
            for(i64 k=K+p;k<(i64)ansD.size();k++){
                u64 t=(u64)(k-K), aa=t/(u64)p, rr=t%(u64)p;
                i64 val;
                if(den==0){ val=(ansK+(i64)Tok%MOD*(i64)(aa%MOD)+(i64)pre[(size_t)rr])%MOD; }
                else { int qa=pInv2((u64)p*aa); i64 g=(i64)((1-qa+MOD)%MOD)*inv1q%MOD;
                       val=(ansK+(i64)Tok*g+(i64)qa*pre[(size_t)rr])%MOD; }
                if((int)val!=ansD[(size_t)k]){
                    fprintf(stderr,"[uoj743b] PERIOD SELF-CHECK FAILED (refusing): n=%lld p=%lld K=%lld k=%lld closed=%lld direct=%lld\n",
                        (long long)n,(long long)p,(long long)K,(long long)k,(long long)val,(long long)ansD[(size_t)k]);
                    abort();
                }
            }
        }
        // ---- queries ----
        u64 acc=0, kmaxu=(u64)kmax;
        size_t fsz=ansD.size();
        for(i64 i=1;i<=q;i++){
            sd^=(sd<<13); sd^=(sd>>7); sd^=(sd<<17);
            u64 k = sd % kmaxu;
            int ans;
            if((size_t)k<fsz) ans=ansD[(size_t)k];
            else if(havePeriod){
                u64 t=k-(u64)K, aa=t/(u64)p, rr=t%(u64)p;
                i64 val;
                if(den==0){ val=(ansK+(i64)Tok%MOD*(i64)(aa%MOD)+(i64)pre[(size_t)rr])%MOD; }
                else { int qa=pInv2((u64)p*aa); i64 g=(i64)((1-qa+MOD)%MOD)*inv1q%MOD;
                       val=(ansK+(i64)Tok*g+(i64)qa*pre[(size_t)rr])%MOD; }
                ans=(int)val;
            } else {
                fprintf(stderr,"[uoj743b] UNREACHABLE-GUARD (refusing): n=%lld k=%llu layers=%zu p=%lld K=%lld\n",
                    (long long)n,(unsigned long long)k,fsz,(long long)p,(long long)K);
                abort();
            }
            acc ^= (u64)((u64)ans*(u64)i);
        }
        char tmp[32]; int len=snprintf(tmp,sizeof(tmp),"%llu\n",acc); out.append(tmp,len);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
