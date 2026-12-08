// UOJ #865 【统一省选2024】季风
// 标准 IO + main。
// 模型：第 i 天风给 (x_{i mod n}, y_{i mod n})，还能自己加 (x_i',y_i')，L1 ≤ k。
// m 天可达的“自行增量”集合 = L1 半径 m*k 的球（L1 球是凸集，m 个 k 球之和 = mk 球）。
// 故 m 可行 ⟺ |x-Sx(m)| + |y-Sy(m)| ≤ m*k，其中 Sx(m)=Σ_{i<m} x_{i mod n}。
// 记 m=q*n+r：h_r(q)=|A-qX|+|B-qY|-q*n*k-r*k（A=x-Px(r), B=y-Py(r)），
// 对 q 是凸分段线性函数，折点只有 A/X 与 B/Y 两个 ⇒ 整数最小值只在 0 与折点 floor/ceil 处。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
using namespace std;
typedef long long ll;
typedef __int128 lll;

static char *ibuf; static size_t ipos=0, ilen=0;
static const size_t IBUFSZ = 1<<22;
static inline int gc(){ if(ipos==ilen){ ilen=fread(ibuf,1,IBUFSZ,stdin); ipos=0; if(!ilen) return -1;} return ibuf[ipos++]; }
static inline bool rd(ll &out){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9') && c!='-') c=gc();
    if(c==-1) return false;
    int sgn=1; if(c=='-'){ sgn=-1; c=gc(); }
    ll v=0; while(c>='0'&&c<='9'){ v=v*10+(c-'0'); c=gc(); }
    out=v*sgn; return true;
}
static inline ll floor_div(ll a, ll b){ // b>0
    if(a>=0) return a/b;
    return -(((-a)+b-1)/b);
}
static inline ll ceil_div(ll a, ll b){  // b>0
    if(a>=0) return (a+b-1)/b;
    return -((-a)/b);
}
// h_r(q) = |A-qX| + |B-qY| - q*nk - rk
static inline lll hval(ll q, ll A, ll B, ll X, ll Y, ll nk, ll rk){
    lll t1 = (lll)A - (lll)q*(lll)X; if(t1<0) t1=-t1;
    lll t2 = (lll)B - (lll)q*(lll)Y; if(t2<0) t2=-t2;
    return t1 + t2 - (lll)q*(lll)nk - (lll)rk;
}
static void prt128(lll v){
    if(v==0){ putchar('0'); putchar('\n'); return; }
    char s[48]; int n=0;
    while(v>0){ s[n++] = char('0' + (int)(v%10)); v/=10; }
    while(n--) putchar(s[n]);
    putchar('\n');
}
static ll wx[100005], wy[100005];

int main(){
    ibuf = (char*)malloc(IBUFSZ);
    ll T; if(!rd(T)) return 0;
    for(ll tc=0; tc<T; ++tc){
        ll n,k,x,y; rd(n); rd(k); rd(x); rd(y);
        ll X=0,Y=0;
        for(ll i=0;i<n;++i){ ll a,b; rd(a); rd(b); wx[i]=a; wy[i]=b; X+=a; Y+=b; }
        const ll nk = n*k;
        const ll absX = X<0?-X:X, absY = Y<0?-Y:Y;
        const ll S = absX + absY - nk;   // 远端每 +1 天（一个整周期）的斜率
        bool got=false; lll best=0;
        ll Px=0, Py=0;
        for(ll r=0;r<n;++r){
            const ll A = x - Px, B = y - Py;
            const ll rk = r*k;
            // 候选整数 q
            ll cand[12]; int cn=0; cand[cn++]=0;
            ll bpmax = 0;
            for(int d=0; d<2; ++d){
                ll den = d==0? X : Y;
                if(den==0) continue;
                ll num = d==0? A : B;
                ll b = den<0? -den : den;
                ll a = den>0? num : -num;
                ll fl = floor_div(a,b), ce = ceil_div(a,b);
                ll add[2] = {fl, ce};
                for(int j=0;j<2;++j){ if(add[j]>=0 && cn<6) cand[cn++]=add[j]; }
                if(ce>=0 && ce>bpmax) bpmax=ce;
                else if(fl>0 && fl>bpmax) bpmax=fl;
            }
            // 取 h 最小的候选
            int bi=0; lll bv=hval(cand[0],A,B,X,Y,nk,rk);
            for(int j=1;j<cn;++j){ lll v=hval(cand[j],A,B,X,Y,nk,rk); if(v<bv || (v==bv && cand[j]<cand[bi])){ bv=v; bi=j; } }
            ll q=-1;
            if(bv<=0){
                ll lo=0, hi=cand[bi];
                while(lo<hi){ ll mid=lo+(hi-lo)/2;
                    if(hval(mid,A,B,X,Y,nk,rk)<=0) hi=mid; else lo=mid+1; }
                q=lo;
            } else if(S<0){
                // 折点之后线性递减：从 bpmax+1 开始倍增找可行上界，再二分（该区间上单调）
                ll lo=bpmax+1, hi=lo;
                while(hval(hi,A,B,X,Y,nk,rk)>0){ hi<<=1; if(hi>((ll)1<<60)) break; }
                if(hval(hi,A,B,X,Y,nk,rk)<=0){
                    while(lo<hi){ ll mid=lo+(hi-lo)/2;
                        if(hval(mid,A,B,X,Y,nk,rk)<=0) hi=mid; else lo=mid+1; }
                    q=lo;
                }
            }
            if(q>=0){
                lll m = (lll)q*(lll)n + (lll)r;
                if(!got || m<best){ best=m; got=true; }
            }
            Px += wx[r]; Py += wy[r];
        }
        if(got) prt128(best); else { putchar('-'); putchar('1'); putchar('\n'); }
    }
    return 0;
}
