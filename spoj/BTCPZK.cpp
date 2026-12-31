/* SPOJ BTCPZK - recover secp256k1 private key k < 2^n (n <= 28) from a
   compressed public key.  Baby-step / giant-step with 2^14 steps each,
   affine done via batched field inversion; candidates verified by full
   affine comparison (x-only match cannot tell P from -P).
   Field: 4x64-bit limbs, p = 2^256 - 2^32 - 977, reduction by folding
   2^256 == 2^32 + 977.  Curve ops in Jacobian coordinates.            */
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
static const u64 P[4] = {0xFFFFFFFEFFFFFC2FULL,0xFFFFFFFFFFFFFFFFULL,0xFFFFFFFFFFFFFFFFULL,0xFFFFFFFFFFFFFFFFULL};
static const u64 C1 = 0x1000003D1ULL;
static inline void reduce_any(u64 *v,int n,u64 *out){
    while(n>4){
        int hn=n-4; u64 h[10]={0}; u128 carry=0;
        for(int i=0;i<hn;i++){ u128 cur=(u128)v[4+i]*C1+carry; h[i]=(u64)cur; carry=cur>>64; }
        h[hn]=(u64)carry; int hn2=hn+1;
        u64 s[10]={0}; u128 cc=0; int i;
        for(i=0;i<4;i++){ u128 cur=(u128)v[i]+(u64)(i<hn2?h[i]:0)+cc; s[i]=(u64)cur; cc=cur>>64; }
        for(;i<hn2;i++){ u128 cur=(u128)h[i]+cc; s[i]=(u64)cur; cc=cur>>64; }
        s[i]=(u64)cc; int nn=(cc!=0)?(i+1):i;
        for(int j=0;j<nn;j++) v[j]=s[j];
        n=nn;
    }
    for(int j=n;j<4;j++) v[j]=0;
    while(1){
        int ge=1;
        for(int j=3;j>=0;j--){ if(v[j]>P[j]){ge=1;break;} if(v[j]<P[j]){ge=0;break;} }
        if(!ge) break;
        u128 b=0;
        for(int j=0;j<4;j++){ u128 cur=(u128)v[j]-P[j]-b; v[j]=(u64)cur; b=(cur>>64)&1; }
    }
    for(int j=0;j<4;j++) out[j]=v[j];
}
static inline void F_mul(u64 *r,const u64 *a,const u64 *b){
    u64 t[8]={0,0,0,0,0,0,0,0};
    for(int i=0;i<4;i++){
        u128 carry=0;
        for(int j=0;j<4;j++){ u128 cur=(u128)a[j]*b[i]+t[i+j]+carry; t[i+j]=(u64)cur; carry=cur>>64; }
        u128 c2=(u128)t[i+4]+(u64)carry; t[i+4]=(u64)c2; u64 cy=(u64)(c2>>64); int k=i+5;
        while(cy){ u128 c3=(u128)t[k]+cy; t[k]=(u64)c3; cy=(u64)(c3>>64); k++; }
    }
    reduce_any(t,8,r);
}
static inline void F_add(u64 *r,const u64 *a,const u64 *b){
    u128 cc=0;
    for(int j=0;j<4;j++){ u128 cur=(u128)a[j]+b[j]+cc; r[j]=(u64)cur; cc=cur>>64; }
    u64 t[5]={r[0],r[1],r[2],r[3],(u64)cc};
    reduce_any(t,5,r);
}
static inline void F_sub(u64 *r,const u64 *a,const u64 *b){
    u128 b0=0;
    for(int j=0;j<4;j++){ u128 cur=(u128)a[j]-b[j]-b0; r[j]=(u64)cur; b0=(cur>>64)&1; }
    if(b0){ u128 cc=0; for(int j=0;j<4;j++){ u128 cur=(u128)r[j]+P[j]+cc; r[j]=(u64)cur; cc=cur>>64; } }
}
static inline int F_zero(const u64 *a){ return !(a[0]|a[1]|a[2]|a[3]); }
static inline int F_eq(const u64 *a,const u64 *b){ return a[0]==b[0]&&a[1]==b[1]&&a[2]==b[2]&&a[3]==b[3]; }
static void F_pow(u64 *r,const u64 *base,const u64 *e){
    u64 res[4]={1,0,0,0},b[4]; for(int i=0;i<4;i++) b[i]=base[i];
    for(int j=3;j>=0;j--) for(int k=63;k>=0;k--){
        F_mul(res,res,res);
        if((e[j]>>k)&1ULL) F_mul(res,res,b);
    }
    for(int i=0;i<4;i++) r[i]=res[i];
}
static void F_inv(u64 *r,const u64 *a){
    u64 e[4]={P[0]-2ULL,P[1],P[2],P[3]};
    F_pow(r,a,e);
}
struct Pt{ u64 x[4],y[4],z[4]; };
static inline int Pt_inf(const Pt &p){ return F_zero(p.z); }
static void Pt_set_aff(Pt &p,const u64 *ax,const u64 *ay){ for(int i=0;i<4;i++){ p.x[i]=ax[i]; p.y[i]=ay[i]; } p.z[0]=1; p.z[1]=p.z[2]=p.z[3]=0; }
static void Pt_set_inf(Pt &p){ for(int i=0;i<4;i++){ p.x[i]=p.y[i]=p.z[i]=0; } }
static void Pt_dbl(Pt &o,const Pt &p){
    if(Pt_inf(p)){ Pt_set_inf(o); return; }
    if(F_zero(p.y)){ Pt_set_inf(o); return; }
    u64 A[4],B[4],C[4],D[4],E[4],Ff[4],t1[4],t2[4];
    F_mul(A,p.x,p.x);
    F_mul(B,p.y,p.y);
    F_mul(C,B,B);
    F_add(t1,p.x,B); F_mul(t1,t1,t1); F_sub(t1,t1,A); F_sub(D,t1,C); F_add(D,D,D);
    F_add(E,A,A); F_add(E,E,A);
    F_mul(Ff,E,E);
    F_sub(t1,Ff,D); F_sub(o.x,t1,D);
    F_sub(t1,D,o.x); F_mul(t1,E,t1);
    F_add(t2,C,C); F_add(t2,t2,t2); F_add(t2,t2,t2);
    F_sub(o.y,t1,t2);
    F_mul(t1,p.y,p.z); F_add(o.z,t1,t1);
}
static void Pt_madd(Pt &o,const Pt &p,const u64 *bx,const u64 *by){
    if(Pt_inf(p)){ Pt_set_aff(o,bx,by); return; }
    u64 Z1Z1[4],U2[4],S2[4],H[4],HH[4],I[4],J[4],R[4],V[4],t1[4],t2[4];
    F_mul(Z1Z1,p.z,p.z);
    F_mul(U2,bx,Z1Z1);
    F_mul(t1,p.z,Z1Z1); F_mul(S2,by,t1);
    F_sub(H,U2,p.x);
    F_sub(R,S2,p.y); F_add(R,R,R);
    if(F_zero(H)){
        if(F_zero(R)){ Pt_dbl(o,p); return; }
        Pt_set_inf(o); return;
    }
    F_mul(HH,H,H);
    F_add(I,HH,HH); F_add(I,I,I);
    F_mul(J,H,I);
    F_mul(V,p.x,I);
    F_mul(t1,R,R); F_sub(t1,t1,J); F_sub(o.x,t1,V); F_sub(o.x,o.x,V);
    F_sub(t1,V,o.x); F_mul(t1,R,t1);
    F_mul(t2,p.y,J); F_add(t2,t2,t2);
    F_sub(o.y,t1,t2);
    F_add(t1,p.z,H); F_mul(t1,t1,t1); F_sub(t1,t1,Z1Z1); F_sub(o.z,t1,HH);
}
static void Pt_toaff(const Pt &p,u64 *ox,u64 *oy){
    u64 zi[4],t[4]; F_inv(zi,p.z);
    F_mul(t,zi,zi); F_mul(ox,p.x,t);
    F_mul(t,t,zi); F_mul(oy,p.y,t);
}
static void hex2limbs(const char *s,u64 *r){ for(int j=0;j<4;j++) r[j]=0; for(int i=0;i<64;i++){ int d=isdigit(s[i])?s[i]-'0':s[i]-'a'+10; r[(63-i)/16]|=(u64)d<<(((63-i)%16)*4); } }

static int M;
static Pt Pt_scalar(const Pt &base,unsigned long long k){
    Pt r; Pt_set_inf(r); Pt b=base;
    while(k){ if(k&1ULL){ Pt t; if(Pt_inf(r)) t=b; else { u64 bx[4],by[4]; Pt_toaff(b,bx,by); Pt_madd(t,r,bx,by); } r=t; } Pt d; Pt_dbl(d,b); b=d; k>>=1ULL; }
    return r;
}

static int verify(unsigned long long k,const Pt &G,const u64 *qx,const u64 *qy){
    if(k==0) return 0;
    Pt p=Pt_scalar(G,k);
    if(Pt_inf(p)) return 0;
    u64 ax[4],ay[4]; Pt_toaff(p,ax,ay);
    return F_eq(ax,qx)&&F_eq(ay,qy);
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    u64 Gx[4],Gy[4];
    hex2limbs("79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798",Gx);
    hex2limbs("483ada7726a3c4655da4fbfc0e1108a8fd17b448a68554199c47d08ffb10d4b8",Gy);
    M = 1<<14;
    vector<Pt> baby(M);
    { Pt cur; Pt_set_aff(cur,Gx,Gy);
      for(int j=1;j<M;j++){ baby[j]=cur; if(j+1<M){ Pt nx; Pt_madd(nx,cur,Gx,Gy); cur=nx; } } }
    /* batch invert z of baby[1..M-1] */
    vector<u64> zinv((size_t)M*4);
    { vector<u64> pref((size_t)M*4); u64 acc[4]={1,0,0,0};
      for(int j=1;j<M;j++){ for(int k=0;k<4;k++) pref[(size_t)j*4+k]=acc[k]; F_mul(acc,acc,baby[j].z); }
      u64 acci[4]; F_inv(acci,acc);
      for(int j=M-1;j>=1;j--){ u64 t[4]; F_mul(t,acci,&pref[(size_t)j*4]); for(int k=0;k<4;k++) zinv[(size_t)j*4+k]=t[k]; F_mul(acci,acci,baby[j].z); } }
    vector<u64> AX((size_t)M*4);
    for(int j=1;j<M;j++){ u64 t[4],a[4]; u64 *zj=&zinv[(size_t)j*4]; F_mul(t,zj,zj); F_mul(a,baby[j].x,t); for(int k=0;k<4;k++) AX[(size_t)j*4+k]=a[k]; }
    unordered_map<unsigned long long, vector<int> > tb; tb.reserve(M*2);
    for(int j=1;j<M;j++) tb[AX[(size_t)j*4]].push_back(j);
    /* A = M*G affine, -A */
    u64 Ax[4],Ay[4],nAy[4];
    { Pt p=baby[M-1]; Pt nx; Pt_madd(nx,p,Gx,Gy); Pt_toaff(nx,Ax,Ay); }
    F_sub(nAy,P,Ay);
    while(T--){
        int n; char hx[130];
        if(scanf("%d %129s",&n,hx)!=2) break;
        u64 qx[4],qy[4];
        hex2limbs(hx+2,qx);
        u64 a[4],e[4],seven[4]={7,0,0,0};
        F_mul(a,qx,qx); F_mul(a,a,qx); F_add(a,a,seven);
        u64 pp1[4]={P[0]+1ULL,P[1],P[2],P[3]};
        for(int j=0;j<4;j++){ u64 hi = (j<3)?(pp1[j+1]<<62):0ULL; e[j]=(pp1[j]>>2)|hi; }
        F_pow(qy,a,e);
        int odd = (int)(qy[0]&1ULL), want = (hx[1]=='3');
        if(odd!=want) F_sub(qy,P,qy);
        unsigned long long found=0;
        Pt G; Pt_set_aff(G,Gx,Gy);
        { auto it=tb.find(qx[0]);
          if(it!=tb.end()) for(size_t q=0;q<it->second.size()&&!found;q++){ int j=it->second[q]; if(F_eq(&AX[(size_t)j*4],qx)&&verify((unsigned long long)j,G,qx,qy)) found=(unsigned long long)j; } }
        if(!found){
            vector<Pt> giant(M);
            Pt cur; Pt_set_aff(cur,qx,qy);
            giant[0]=cur;
            for(int i=1;i<M;i++){ Pt nx; Pt_madd(nx,cur,Ax,nAy); cur=nx; giant[i]=cur; }
            vector<char> bad(M,0);
            for(int i=1;i<M;i++) if(Pt_inf(giant[i])) bad[i]=1;
            vector<u64> pref((size_t)M*4); u64 acc[4]={1,0,0,0};
            for(int i=1;i<M;i++){ for(int k=0;k<4;k++) pref[(size_t)i*4+k]=acc[k]; if(!bad[i]) F_mul(acc,acc,giant[i].z); }
            u64 acci[4]; F_inv(acci,acc);
            for(int i=M-1;i>=1&&!found;i--){
                u64 zi[4];
                { u64 t[4]; for(int k=0;k<4;k++) t[k]=pref[(size_t)i*4+k]; F_mul(zi,acci,t); }
                if(!bad[i]) F_mul(acci,acci,giant[i].z);
                if(bad[i]){ unsigned long long c=(unsigned long long)i*M; if(verify(c,G,qx,qy)) found=c; continue; }
                u64 t[4],ax[4]; F_mul(t,zi,zi); F_mul(ax,giant[i].x,t);
                auto it=tb.find(ax[0]);
                if(it!=tb.end()) for(size_t q=0;q<it->second.size()&&!found;q++){
                    int j=it->second[q];
                    if(!F_eq(&AX[(size_t)j*4],ax)) continue;
                    unsigned long long c1=(unsigned long long)i*M+(unsigned long long)j;
                    if(c1>0&&c1<(1ULL<<28)&&verify(c1,G,qx,qy)){ found=c1; break; }
                    unsigned long long base=(unsigned long long)i*M;
                    if(base>j){ unsigned long long c2=base-(unsigned long long)j; if(c2>0&&c2<(1ULL<<28)&&verify(c2,G,qx,qy)){ found=c2; break; } }
                }
            }
        }
        printf("%016llx%016llx%016llx%016llx\n",0ULL,0ULL,0ULL,(unsigned long long)found);
    }
    return 0;
}
