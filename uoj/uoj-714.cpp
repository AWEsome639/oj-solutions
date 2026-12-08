// UOJ #714 【北大集训2021】随机游走
// 结论（自推，已用图级穷举 n<=6,m<=5 + 配置级 DP n<=10,m<=40 验证）：
// 最优图 = 节点1加 b 条自环 + 对每个 i=2..n-1 加 a_i 条 i->1 的边（全部回边指向1）。
// 令 c_i=a_i+1, L=n-2, K=n-1, S=m+n，则 E = A_{n-1}-1，
//   A_2=(b+2)c_2+1, A_j=c_j A_{j-1}+1.
// 最优配置：把 S 均衡拆成 K 个因子（特殊因子 b+2 与 c_2..c_{n-1}），
//   q=floor(S/K), r=S%K；q>=2 时 b+2=q，多出的 r 个 1 从最右层 c_{K} 往左放；
//   q==1 时 b+2=2 先占一个 1，其余 r-1 个从最右层放。
// 用 2x2 矩阵 [[c,1],[0,1]] 快速幂处理成段相同的 c。
#include <cstdio>
#include <cstring>
#include <cstdlib>
typedef unsigned long long ull;
static ull P;
struct M2 { ull a,b,c,d; };
static inline M2 mul(const M2&x, const M2&y){
    M2 r;
    r.a=(x.a*y.a + x.b*y.c)%P;
    r.b=(x.a*y.b + x.b*y.d)%P;
    r.c=(x.c*y.a + x.d*y.c)%P;
    r.d=(x.c*y.b + x.d*y.d)%P;
    return r;
}
// A -> c*A+1，连续 len 次
static ull run(ull A, ull c, ull len){
    if(len==0) return A;
    M2 base; base.a=(c-1)%P+1; base.a%=P; base.b=1%P; base.c=0; base.d=1%P;
    base.a=c%P;
    M2 r; r.a=1%P; r.b=0; r.c=0; r.d=1%P;
    while(len){ if(len&1ULL) r=mul(r,base); base=mul(base,base); len>>=1; }
    return ((r.a%P)*(A%P) + r.b)%P;
}
static ull rd(){
    int ch; while((ch=getchar_unlocked())<'0'||ch>'9'); 
    ull x=0; while(ch>='0'&&ch<='9'){ x=x*10+(ull)(ch-'0'); ch=getchar_unlocked(); }
    return x;
}
int main(){
    int T=(int)rd();
    for(int tc=0;tc<T;tc++){
        ull n=rd(), m=rd(), p=rd();
        P=p;
        if(n==1){ printf("0\n"); continue; }
        if(n==2){ printf("%llu\n", 1%P); continue; }
        if(P<1){ abort(); }
        ull K=n-1, S=m+n;          // S <= 1e18+1e9
        ull q=S/K, r=S%K;
        ull special, base, thr;     // c_j = base+1 for j>=thr, else base
        if(q==1){ special=2; base=1; thr=K-r+2; }
        else    { special=q; base=q; thr=K-r+1; }
        ull c2 = (2>=thr)? base+1 : base;
        ull A=(special%P)*(c2%P)%P; A=(A+1)%P;
        if(K>=3){
            ull lo=3;
            ull endA = (thr-1<K)? thr-1 : K;
            if(endA>=lo) A=run(A, base, endA-lo+1);
            ull startB = (thr>3)? thr : 3;
            if(startB<=K) A=run(A, base+1, K-startB+1);
        }
        ull ans=(A + P - 1%P)%P;
        printf("%llu\n", ans);
    }
    return 0;
}
