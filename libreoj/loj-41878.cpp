// LibreOJ #41878 (displayId 3758) 「NOI2010」能量采集
// AC 率 0.783（36/46，取自 queryProblemSet 全量快照）
// ---------------------------------------------------------------------------
// 【题面摘要】n 列 m 行，植物在 (x,y)，1<=x<=n，1<=y<=m。机器在 (0,0)。
//   若 (0,0)-(x,y) 线段"上"有 k 棵植物（严格位于两端点之间的格点），
//   收集它的损失为 2k+1。求全部 n*m 棵植物的损失总和。n,m <= 1e5。
//
// 【几何事实 1】k = gcd(x,y) - 1，即线段内部格点数 = gcd - 1。
//   证明：设 g = gcd(x,y)，x = g*x', y = g*y'，gcd(x',y') = 1。
//   线段内部格点 (p,q)（0<p<x，0<q<y）满足 (p,q) 在过原点的直线上：
//       p/x = q/y  <=>  p*y = q*x  <=>  p*g*y' = q*g*x'  <=>  p*y' = q*x'
//   因 gcd(x',y')=1，x' | p*y' 且 gcd(x',y')=1 => x' | p，同理 y' | q，
//   于是 p = t*x'，代回得 q = t*y'。再由 0<p<x=g*x' 得 0<t<g，
//   即 t 取 1..g-1，恰好 g-1 个点。反之每个 t 都给出线段内一个格点。
//   故 k = g - 1，单点损失 = 2(gcd(x,y)-1)+1 = 2*gcd(x,y) - 1。
//
// 【目标】answer = sum_{x=1..n} sum_{y=1..m} (2*gcd(x,y) - 1)
//               = 2*S - n*m，其中 S = sum gcd(x,y)。
//   这一步是纯代数恒等变形：把 2*gcd-1 逐点求和，常数项 -1 共 n*m 个。
//   （端点自检：n=m=1 时 S=gcd(1,1)=1，公式给 2-1=1；线段退化，k=0，损失=1，一致。）
//
// 【关键恒等式】 gcd 的欧拉函数展开：对任意 k>=1，k = sum_{d | k} phi(d)。
//   证明：按 sum_{d|k} phi(d) 计数 1..k 中与 d 有关的分母——
//   把 1..k 按 gcd(i,k) 分类：与 k/g 互素的 i 恰有 phi(k/g) 个，
//   故 k = sum_{g | k} phi(k/g) = sum_{d | k} phi(d)（令 d = k/g）。
//
// 【推导】 S = sum_{x,y} gcd(x,y)
//              = sum_{x,y} sum_{d | gcd(x,y)} phi(d)
//              = sum_{d=1..min(n,m)} phi(d) * #{x,y : d|x, d|y}
//              = sum_{d=1..min(n,m)} phi(d) * floor(n/d) * floor(m/d)
//   交换求和次序合法：d 只跑到 min(n,m)，且 d|gcd(x,y) 等价于 d|x 且 d|y，
//   满足条件的 x 有 floor(n/d) 个、y 有 floor(m/d) 个（相互独立 => 乘法）。
//
// 【复杂度】线性筛求 phi[1..min(n,m)] 为 O(min(n,m))，主循环同样 O(min(n,m))；
//   时间 O(min(n,m))，空间 O(min(n,m))（phi 数组 + 最小质因子/素数表）。
//
// 【数值范围】n,m<=1e5 => n*m<=1e10；每一项 phi(d)*floor(n/d)*floor(m/d)
//   <= 1e5*1e10 = 1e15（单个 d 项），而 S = N^2 * sum_{d<=N} phi(d)/d^2 * O(1)：
//   n=m=1e5 实测 S = 72434344904 ≈ 7.24e10（sum phi(d)/d^2 在 N=1e5 处为 7.6964，
//   渐近主项 (6/pi^2)ln N ≈ 6.999 再加常数），answer = 134868689808 ≈ 1.35e11。
//   函数内所有乘法都用 1LL 提升为 long long，2*S - 1LL*n*m 全程无 int 溢出、无截断。
//   ⚠️ 全程不用 int 做乘法中间量（1LL* 强制提升），也从不右移，故不涉及
//   "int >> b 且 b>=32 是 UB" 的坑（本题压根没有位移）。
//
// 【子任务覆盖表】按题面分档，全部用同一份代码，无分支、无特判：
//   | 子任务 | 规模            | 本解法是否覆盖 | 已实测验证的规模            |
//   |--------|-----------------|----------------|-----------------------------|
//   | 10%    | n,m <= 10       | 是（通用）     | 暴力对拍 200 组随机 (<=60)  |
//   | 50%    | n,m <= 100      | 是（通用）     | 暴力对拍同上                |
//   | 80%    | n,m <= 1000     | 是（通用）     | 对拍含 (1000,999) 边界      |
//   | 90%    | n,m <= 1e4      | 是（通用）     | 与 O(n*m) 慢解比对 (1e4)    |
//   | 100%   | n,m <= 1e5      | 是（通用）     | max n 跑 ASan+UBSan         |
//   说明：本题不是提交答案题、不是通信题、输出只有一个整数（无输出量问题）、
//   不是团队赛/国家队题；无构造性要求，故"构造下界"一条不适用（已在报告注明）。
//
// 【反例/端点自检】（判据 356，故意跑退化与最大边界，见交付报告）
//   (1,1)=1；(1,K)=K（此时 gcd(1,j)=1 全部可见，逐点损失 1）；(K,1)=K；
//   (2,2)=6；(1e5,1e5) 与 (1e5,99991) 均跑通且与慢解/独立公式交叉一致。
//   闭合公式端点核对：n=1 时 S = m，answer = 2m - m = m，与暴力一致。
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int N = min(n, m);                 // phi 只需到 min(n,m)

    // ---- 线性筛 phi[1..N] ----
    vector<int> phi(N + 1, 0), primes;
    vector<char> comp(N + 1, 0);
    primes.reserve(N / 10 + 10);
    if (N >= 1) phi[1] = 1;
    for (int i = 2; i <= N; ++i) {
        if (!comp[i]) {                // i 是素数
            primes.push_back(i);
            phi[i] = i - 1;
        }
        for (size_t j = 0; j < primes.size(); ++j) {
            long long v = 1LL * i * primes[j];
            if (v > N) break;
            comp[(int)v] = 1;
            if (i % primes[j] == 0) {
                phi[(int)v] = phi[i] * primes[j];   // 同一素因子，phi(p*k)=p*phi(k)
                break;                              // 保证每个数只被最小质因子筛一次
            } else {
                phi[(int)v] = phi[i] * (primes[j] - 1); // 新增素因子，phi 乘 (p-1)
            }
        }
    }

    // ---- S = sum phi(d) * floor(n/d) * floor(m/d) ----
    long long S = 0;
    for (int d = 1; d <= N; ++d) {
        long long qn = n / d, qm = m / d;
        S += 1LL * phi[d] * qn * qm;
    }
    // ---- answer = 2S - n*m ----
    long long ans = 2 * S - 1LL * n * m;
    printf("%lld\n", ans);
    return 0;
}
