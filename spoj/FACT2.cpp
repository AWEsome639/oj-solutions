#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;

static u128 N;
static u64  N0INV;
static u128 R2;

static inline u64 inv64(u64 n){
    u64 x = 1;
    for(int i=0;i<6;i++) x *= (u64)(2 - n*x);
    return (u64)(0 - x);
}

/* Montgomery multiply, 2 limbs unrolled. Requirement: odd modulus, a,b < N, N < 2^96 */
static inline u128 mm(u128 a, u128 b){
    u64 a0=(u64)a, a1=(u64)(a>>64), b0=(u64)b, b1=(u64)(b>>64);
    u64 n0=(u64)N, n1=(u64)(N>>64), kk=N0INV;
    u64 t2=0, t3=0;
    u128 p = (u128)a0*b0;
    u64 t0=(u64)p, cy=(u64)(p>>64);
    p = (u128)a0*b1 + cy;
    u64 t1=(u64)p; cy=(u64)(p>>64);
    t2 = cy;
    p = (u128)a1*b0 + t1;
    t1=(u64)p; cy=(u64)(p>>64);
    p = (u128)a1*b1 + t2 + cy;
    t2=(u64)p; t3=(u64)(p>>64);
    u64 m0 = t0*kk;
    p = (u128)m0*n0 + t0; cy=(u64)(p>>64);
    p = (u128)m0*n1 + t1 + cy;
    t1=(u64)p; cy=(u64)(p>>64);
    p = (u128)t2 + cy; t2=(u64)p; t3 += (u64)(p>>64);
    u64 m1 = t1*kk;
    p = (u128)m1*n0 + t1; cy=(u64)(p>>64);
    p = (u128)m1*n1 + t2 + cy;
    t2=(u64)p; cy=(u64)(p>>64);
    t3 += cy;
    u128 r = (u128)t2 | ((u128)t3<<64);
    if(r>=N) r-=N;
    return r;
}

static void setupMont(u128 n){
    N=n; N0INV=inv64((u64)n);
    u128 x=1%N;
    for(int i=0;i<256;i++){ x+=x; if(x>=N) x-=N; }
    R2=x;
}

static inline u128 gcd128(u128 a, u128 b){
    while(b){ u128 t=a%b; a=b; b=t; }
    return a;
}

static u128 mpow(u128 a, u128 e){
    u128 x=mm(a,R2), r=mm(1,R2);
    while(e){
        if(e&1) r=mm(r,x);
        x=mm(x,x); e>>=1;
    }
    return mm(r,1);
}

static u64 rngState = 88172645463325252ULL;
static inline u64 xrnd(){ rngState^=rngState<<13; rngState^=rngState>>7; rngState^=rngState<<17; return rngState; }

static bool isPrime(u128 n){
    if(n<2) return false;
    static const unsigned sp[25]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
    for(int i=0;i<25;i++){ if(n==sp[i]) return true; if(n%sp[i]==0) return false; }
    setupMont(n);
    u128 d=n-1; int s=0;
    while(!(d&1)){ d>>=1; s++; }
    for(int i=0;i<25;i++){
        u128 x=mpow(sp[i],d);
        if(x==1 || x==n-1) continue;
        bool comp=true;
        for(int r=1;r<s;r++){ x=mm(mm(x,x),R2); if(x==n-1){ comp=false; break; } }
        if(comp) return false;
    }
    return true;
}

/* ---- 64-bit fast path ---- */
static inline u64 mul64(u64 a, u64 b, u64 m){ return (u64)((u128)a*b % m); }

static bool isPrime64(u64 n){
    if(n<2) return false;
    static const unsigned sp[25]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
    for(int i=0;i<25;i++){ if(n==sp[i]) return true; if(n%sp[i]==0) return false; }
    u64 d=n-1; int s=0;
    while(!(d&1)){ d>>=1; s++; }
    for(int i=0;i<25;i++){
        u64 x=1,a=sp[i],e=d,m=n;
        while(e){ if(e&1) x=mul64(x,a,m); a=mul64(a,a,m); e>>=1; }
        if(x==1 || x==n-1) continue;
        bool comp=true;
        for(int r=1;r<s;r++){ x=mul64(x,x,n); if(x==n-1){ comp=false; break; } }
        if(comp) return false;
    }
    return true;
}

static u64 brent64(u64 n){
    if(!(n&1)) return 2;
    if(n%3==0) return 3;
    for(int attempt=0;attempt<50;attempt++){
        u64 c=(xrnd()%(n-1))+1, y=(xrnd()%(n-1))+1;
        u64 m=128, g=1, r=1, q=1, x=0, ys=0;
        while(g==1){
            x=y;
            for(u64 i=0;i<r;i++){ y=(mul64(y,y,n)+c)%n; }
            u64 k=0;
            while(k<r && g==1){
                ys=y;
                u64 lim=(r-k<m)?(r-k):m;
                for(u64 i=0;i<lim;i++){
                    y=(mul64(y,y,n)+c)%n;
                    u64 d=(x>y)?(x-y):(y-x);
                    q=mul64(q,d,n);
                }
                u64 a=q,b=n;
                while(b){ u64 t=a%b; a=b; b=t; }
                g=a;
                k+=lim;
            }
            r<<=1;
            if(r>(u64)4000000000ULL) break;
        }
        if(g==n){
            g=1;
            while(g==1){
                ys=(mul64(ys,ys,n)+c)%n;
                u64 d=(x>ys)?(x-ys):(ys-x);
                u64 a=d,b=n;
                while(b){ u64 t=a%b; a=b; b=t; }
                g=a;
            }
        }
        if(g!=1 && g!=n) return g;
    }
    return n;
}

/* ---- 128-bit rho, entirely inside the Montgomery domain ---- */
static u128 brent128(u128 n){
    if(!(n&1)) return 2;
    if(n%3==0) return 3;
    for(int attempt=0;attempt<50;attempt++){
        setupMont(n);
        u128 c = mm((u128)xrnd()%n, R2);
        u128 y = mm((u128)xrnd()%n, R2);
        u128 m = 128, g = 1, r = 1, q = mm(1,R2), x = 0, ys = 0;
        while(g==1){
            x = y;
            for(u128 i=0;i<r;i++){ y = mm(y,y); y += c; if(y>=n) y-=n; }
            u128 k = 0;
            while(k<r && g==1){
                ys = y;
                u128 lim = (r-k<m) ? (r-k) : m;
                for(u128 i=0;i<lim;i++){
                    y = mm(y,y); y += c; if(y>=n) y-=n;
                    u128 d = (x>y) ? (x-y) : (y-x);
                    q = mm(q,d);
                }
                g = gcd128(q,n);
                k += lim;
            }
            r <<= 1;
            if(r > (u128)4000000000ULL) break;
        }
        if(g==n){
            g = 1;
            while(g==1){
                ys = mm(ys,ys); ys += c; if(ys>=n) ys-=n;
                g = gcd128((x>ys)?(x-ys):(ys-x), n);
            }
        }
        if(g!=1 && g!=n) return g;
    }
    return n;
}

static void factor(u128 n, vector<u128>& out){
    if(n==1) return;
    if(isPrime(n)){ out.push_back(n); return; }
    u128 d = (n <= (u128)0xFFFFFFFFFFFFFFFFULL) ? (u128)brent64((u64)n) : brent128(n);
    if(d==n || d==1) return;
    factor(d,out);
    factor(n/d,out);
}

static string toStr(u128 v){
    if(v==0) return "0";
    string s;
    while(v){ s.push_back(char('0'+(int)(v%10))); v/=10; }
    reverse(s.begin(),s.end());
    return s;
}

int main(){
    static const unsigned smallp[168]={
 2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,
 101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,181,191,193,197,199,
 211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,293,307,311,313,317,331,337,347,349,353,359,367,373,379,383,389,397,
 401,409,419,421,431,433,439,443,449,457,461,463,467,479,487,491,499,503,509,521,523,541,547,557,563,569,571,577,587,593,599,
 601,607,613,617,619,631,641,643,647,653,659,661,673,677,683,691,701,709,719,727,733,739,743,751,757,761,769,773,787,797,
 809,811,821,823,827,829,839,853,857,859,863,877,881,883,887,907,911,919,929,937,941,947,953,967,971,977,983,991,997};
    string tok;
    vector<u128> res;
    vector<string> outs;
    while(cin>>tok){
        string digits;
        for(char ch:tok) if(ch>='0'&&ch<='9') digits.push_back(ch);
        if(digits.empty()) continue;
        u128 v=0;
        for(char ch:digits) v = v*10 + (u128)(ch-'0');
        if(v==0) break;
        map<u128,int> cnt;
        for(int i=0;i<168;i++){
            unsigned p=smallp[i];
            while(v % p == 0){ cnt[p]++; v/=p; }
            if(v==1) break;
        }
        if(v>1){
            res.clear();
            factor(v,res);
            for(size_t i=0;i<res.size();i++) cnt[res[i]]++;
        }
        string line;
        for(map<u128,int>::iterator it=cnt.begin(); it!=cnt.end(); ++it){
            if(!line.empty()) line.push_back(' ');
            line += toStr(it->first);
            line.push_back('^');
            line += to_string(it->second);
        }
        outs.push_back(line);
    }
    for(size_t i=0;i<outs.size();i++) cout<<outs[i]<<"\n";
    return 0;
}
