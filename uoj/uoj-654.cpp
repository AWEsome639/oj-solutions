// UOJ #654 【ULR #2】后门
// S(A) 对 A 线性：S(A) = Σ_i w(L,i)·A_i（w 只依赖长度 L 与下标 i）
// 把状态写成 (i,m)，m = L-i（含 i 自身到末尾的位置数）：
//   (i,m) --d--> (⌊i/d⌋, ⌈m/d⌉)   d ∈ [2, i+m]，终态 (0,1) 计 1
// 对称性：w(i,m) = w(m-1, i+1)（因 ⌈m/d⌉=⌊(m-1)/d⌋+1、⌈(i+1)/d⌉=⌊i/d⌋+1）
// 闭合式：i<m 时 w(i,m) = g(m) + c(i)，其中
//   c(i) = i + Σ_{d=2..i} c(⌊i/d⌋)，c(0)=0
// c 的差分 a(n)=c(n)-c(n-1) 满足 2a(n) = 1 + (a*1)(n)，即
//   a(n) = 1 + Σ_{d|n, d<n} a(d)  ⇒  a(1)=1, a(n)=2K(n) (n≥2, K=有序分解数)
//   ⇒ c(x) = 2g(x+1)-1，  g(N) = Σ_{n<N} K(n)
// 最终权重（L=n，m=n-i）：
//   n=1                 : w = 1                         （答案就是 A_0）
//   i=0                 : w = g(n)
//   1≤i<m               : w = g(m) + 2g(i+1) - 1
//   i≥m 且 m≥2          : w = g(i+1) + 2g(m) - 1
//   i=n-1（m=1）        : w = g(n)                       （c(0)=0）
// 全程 unsigned 32 位算术 = 天然的 mod 2^32。
#include <cstdio>
#include <vector>
namespace GenHelper
{
    unsigned z1,z2,z3,z4,b;
    unsigned read()
    {
        b=((z1<<6)^z1)>>13;
        z1=((z1&4294967294U)<<18)^b;
        b=((z2<<2)^z2)>>27;
        z2=((z2&4294967288U)<<2)^b;
        b=((z3<<13)^z3)>>21;
        z3=((z3&4294967280U)<<7)^b;
        b=((z4<<3)^z4)>>12;
        z4=((z4&4294967168U)<<13)^b;
        return (z1^z2^z3^z4);
    }
    void srand(int x)
    {
        z1=x;
        z2=(~x)^0x233333333U;
        z3=x^0x1234598766U;
        z4=(~x)+51;
    }
}
using namespace GenHelper;
typedef unsigned u32;
static std::vector<u32> K,S,G;      // K: 有序分解数(1..n); S: K 的约数和缓冲; G[L]=g(L)
static void build(int n)            // O(n log n) 的 "push 筛"
{
    K.assign(n+1,0);
    S.assign(n+1,0);
    for(int j=2;j<=n;j++) S[j]=1;   // K(1)=1 推给所有合/素数
    K[1]=1;
    for(int m=2;m<=n;m++)
    {
        K[m]=S[m];                  // 此时 S[m] = Σ_{d|m,d<m} K(d)
        for(int j=m+m;j<=n;j+=m) S[j]+=K[m];
    }
    G.assign(n+2,0);
    u32 s=0;
    for(int N=2;N<=n+1;N++){ s+=K[N-1]; G[N]=s; }   // G[N]=g(N)=Σ_{k<N}K(k)
}
int main()
{
    int n,seed;
    if(scanf("%d %d",&n,&seed)!=2) return 0;
    if(n==1){ srand(seed); printf("%u\n",read()); return 0; }
    build(n);
    srand(seed);
    u32 ans=0;
    for(int i=0;i<n;i++)
    {
        u32 a=read();
        int m=n-i;
        u32 w;
        if(i==0)      w=G[m];
        else if(i<m)  w=G[m]+2u*G[i+1]-1u;
        else if(m>=2) w=G[i+1]+2u*G[m]-1u;
        else          w=G[i+1];
        ans+=a*w;                   // unsigned 溢出 = mod 2^32
    }
    printf("%u\n",ans);
    return 0;
}
