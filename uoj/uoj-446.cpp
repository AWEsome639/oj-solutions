// UOJ #446 【集训队作业2018】传送门
// 函数式交互题：实现 adjust(N,a,b)，通过 Inc/Dec 把 a 变成 b。
//
// 路线（来自公开题解，按路线重写，不抄代码）：
//   不变量：Σa mod N 在 Inc/Dec 下不变（Inc 是 a[a[x]]-- 且 a[x]++，模 N）。
//   若 a 全为不动点 a[i]=i，则所有 Inc/Dec 都是空操作，故只有 a==b 有解。
//   其余情况恒有解，构造：
//     取第一个 a[p]!=p 的 p，把下标环从 p 开始看。
//     先把 a[p] 加到 p-1（此时 a[p] 沿途不会等于 p，故操作都非空）。
//     再对 x=p-1,p-2,...,p+2 逐个归位：此时 a[p]=x，
//       二元组 [Dec(p),Inc(p)] 的净效果是 a[x]++、a[x-1]--（各模 N），
//       把 a[x] 抬到目标-1，再 Dec(p) 既让 a[x] 到目标、又让 a[p]=x-1。
//     最后 Inc(p) 直到 a[p]=b[p]，途中把环上区间 (p,b[p]) 的每个位置各减 1。
//     因此主阶段这些位置的暂定目标是 b[i]+1（先预加 1 抵消），
//     而 p+1 号位不单独归位，由 Σ 不变量自动落到 b[p+1]+1，再被最后一轮减成 b[p+1]。
//   总操作数 O(N^2)，N=1000 时约 2*10^6 次，远小于交互库保证的 2*10^7 次/秒。
//
// 关键：Inc/Dec 不会改 adjust 形参 a，必须自己维护影子状态 cur[]。

#include "portals.h"

namespace {
int n;
int cur[1005];  // 影子状态：当前每扇门的等级
int tar[1005];  // 暂定目标 b'（局部拷贝，不改题面给的 b）

inline void simInc(int x) {
    int t = cur[x];
    cur[t] = (cur[t] + n - 1) % n;
    cur[x] = (cur[x] + 1) % n;
    Inc(x);
}

inline void simDec(int x) {
    int t = cur[x];
    cur[t] = (cur[t] + 1) % n;
    cur[x] = (cur[x] + n - 1) % n;
    Dec(x);
}
}  // namespace

int adjust(int N, int* a, int* b) {
    n = N;
    long long sa = 0, sb = 0;
    for (int i = 0; i < n; ++i) {
        cur[i] = a[i];
        tar[i] = b[i];
        sa += a[i];
        sb += b[i];
    }

    // 必要条件一：Σa ≡ Σb (mod N)
    if (((sa - sb) % n + n) % n != 0) return -1;

    // 第一个非不动点；全是不动点则没有任何有效操作
    int p = 0;
    while (p < n && a[p] == p) ++p;
    if (p == n) {
        for (int i = 0; i < n; ++i)
            if (a[i] != b[i]) return -1;
        return 0;
    }

    // 预补偿：最后一轮 Inc(p) 会把环上区间 (p, b[p]) 的每个位置各减 1
    for (int i = (p + 1) % n; i != b[p]; i = (i + 1) % n)
        tar[i] = (tar[i] + 1) % n;

    // 阶段 A：把 a[p] 抬到 p-1
    while (cur[p] != (p + n - 1) % n) simInc(p);

    // 阶段 B：从 p-1 逆序归位到 p+2（p+1 与 p 留给最后一轮）
    const int stop = (p + 1) % n;
    while (cur[p] != stop) {
        int x = cur[p];                    // 当前要归位的位置，a[p]=x 保证二元组有效
        int want = (tar[x] + n - 1) % n;   // 抬到目标-1，最后一次 Dec 补上
        while (cur[x] != want) {
            simDec(p);  // 净效果 a[x]++ 、a[x-1]--
            simInc(p);
        }
        simDec(p);      // a[x] 到目标，a[p] 变成 x-1，进入下一个位置
    }

    // 阶段 C：a[p] 从 p+1 走到 b[p]，同一次操作把 (p,b[p]) 上预加的 1 减回去
    while (cur[p] != b[p]) simInc(p);
    return 0;
}
