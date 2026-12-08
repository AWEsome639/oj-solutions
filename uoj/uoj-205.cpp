// UOJ #205. 【APIO2016】Fireworks
// 形态：标准 IO（附件只有 ex_fireworks1.in/.out，无 xxx.h / grader.cpp）=> 必须有 main
// 做法：树形 DP 的代价函数 f_u(x) 是下凸分段一次函数；用"拐点表示 + 可并大根堆（左偏树）"
//       做凸包的闵可夫斯基和。每条边 c 等价于：把斜率为 0 的那段整体右移 c、左端插入
//       向量 (c,-c)、右端只保留一条斜率 +1 的射线 —— 即把堆里最大的两个拐点取出，
//       加上 c 再放回，其余高出斜率 1 的拐点直接弹掉。
//       答 = 所有边权之和 - 堆中剩余拐点横坐标之和。
#include <cstdio>

static const int MAXV = 600020;   // 堆结点上限 2*(N+M) <= 600000
static const int MAXN = 300005;   // 顶点数 N+M <= 300000

// 左偏树（大根堆），全部用全局数组，避免 new/delete
long long key_[MAXV];             // 拐点横坐标（路径和，最大 3e14 -> long long）
int lc[MAXV], rc[MAXV], dist_[MAXV];
int used_ = 0;

int fa_[MAXN], edge_[MAXN], son_[MAXN], hp_[MAXN];

static int newNode(long long v) {
    ++used_;
    key_[used_] = v;
    lc[used_] = 0;
    rc[used_] = 0;
    dist_[used_] = 0;
    return used_;
}

// 合并两个左偏树，返回新根；递归深度 O(log n)（靠 dist 保证）
static int meld(int x, int y) {
    if (x == 0) return y;
    if (y == 0) return x;
    if (key_[x] < key_[y]) { int t = x; x = y; y = t; }
    rc[x] = meld(rc[x], y);
    if (dist_[lc[x]] < dist_[rc[x]]) { int t = lc[x]; lc[x] = rc[x]; rc[x] = t; }
    dist_[x] = dist_[rc[x]] + 1;
    return x;
}

static int popRoot(int x) {
    return meld(lc[x], rc[x]);
}

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int tot = n + m;                      // 0..tot-1，0 即开关(1 号点)
    long long sumC = 0;
    for (int i = 1; i < tot; ++i) {       // 0 下标 i 对应原题 i+1 号点
        int p = 0, w = 0;
        if (scanf("%d %d", &p, &w) != 2) return 0;
        fa_[i] = p - 1;
        edge_[i] = w;
        ++son_[fa_[i]];
        sumC += (long long)w;
    }

    // 输入保证 P_i < i，所以按编号倒序处理就是自底向上，不必建邻接表
    for (int u = tot - 1; u > 0; --u) {
        long long l = 0, r = 0;
        if (u < n) {                              // 0 下标 1..n-1 是分叉点
            for (int k = 1; k < son_[u]; ++k)      // 弹掉 son-1 个最高的拐点（斜率 >=2 的部分）
                hp_[u] = popRoot(hp_[u]);
            r = key_[hp_[u]];                      // 剩下最高的两个就是斜率 0 线段的右/左端
            hp_[u] = popRoot(hp_[u]);
            l = key_[hp_[u]];
            hp_[u] = popRoot(hp_[u]);
        } else {
            l = 0;                                 // 烟花(叶子)：f(x)=|x-c|，插入 c 两次
            r = 0;
        }
        hp_[u] = meld(hp_[u], meld(newNode(l + (long long)edge_[u]),
                                   newNode(r + (long long)edge_[u])));
        hp_[fa_[u]] = meld(hp_[fa_[u]], hp_[u]);
    }

    for (int k = 0; k < son_[0]; ++k)             // 根没有父边，多出来的拐点直接弹掉
        hp_[0] = popRoot(hp_[0]);

    long long ans = sumC;                         // 取斜率 0 处的值：sumC - sum(拐点)
    while (hp_[0] != 0) {
        ans -= key_[hp_[0]];
        hp_[0] = popRoot(hp_[0]);
    }
    printf("%lld\n", ans);
    return 0;
}
