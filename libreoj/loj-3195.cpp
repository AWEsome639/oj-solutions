// ===========================================================================
//  LOJ #3195  「eJOI2019」异或橙子 (XORanges)
//  displayId = 3195, API id = 3195
//  https://loj.ac/p/3195    1000 ms / 64 MiB / checker = lines / 5 个子任务
//
//  题意：长度为 n 的非负整数序列 a[1..n]，q 次操作：
//    (1) 1 i j  把 a[i] 改成 j；
//    (2) 2 l u  输出 [l,u] 内“所有子区间的异或和”的异或和（即
//               XOR_{l<=x<=y<=u} ( a[x] xor a[x+1] xor ... xor a[y] ) ）。
//  数据范围：0 <= a_i <= 1e9，1 <= n,q <= 2e5。
//
// ============================ 推导与证明 ============================
//
//  一、把“子区间的异或和”拆到单个位置上
//
//  查询 [l,u]，记 cnt(p) 为包含位置 p 的子区间 [x,y]（l<=x<=p<=y<=u）的个数。
//  x 有 p-l+1 种取法（l..p），y 有 u-p+1 种取法（p..u），且 x,y 的取法互相独立，
//  故
//        cnt(p) = (p-l+1) * (u-p+1).
//
//  一个数 v 在异或和中出现偶数次就会被消掉。把“所有子区间异或和”整体展开，
//  位置 p 上的 a[p] 恰好被累加 cnt(p) 次（每包含 p 的子区间贡献一次），所以
//
//        答案 = XOR_{p=l..u, cnt(p) 为奇数} a[p].        ……(*)
//
//  这是异或的幂等性 x xor x = 0 的直接推论，不需要前缀异或技巧。
//
//  二、cnt(p) 奇偶性的判定（关键一步）
//
//  cnt(p) 是奇数 <=> 两个因子 (p-l+1) 与 (u-p+1) 都是奇数
//              <=> (p-l) 与 (u-p) 都是偶数
//              <=> p ≡ l (mod 2) 且 p ≡ u (mod 2).
//
//  于是分两类：
//    * l 与 u 奇偶性不同：不存在同时满足 p≡l、p≡u 的 p，
//      由 (*) 得答案 = 0（空异或和，不是“没有方案”）。
//    * l 与 u 奇偶性相同：满足条件的 p 恰为 [l,u] 中与 l 同奇偶的全部下标，
//      答案 = XOR_{p in [l,u], p ≡ l (mod 2)} a[p].
//
//  三、数据结构
//
//  上式只依赖“下标奇偶性相同的元素的前缀异或”。用两棵按 1-based 下标组织的
//  XOR 树状数组：bit[0] 存偶数下标，bit[1] 存奇数下标。
//    * 修改 a[x] -> y：对 bit[x&1] 做异或差分，增量为 a[x] xor y
//      （XOR 的“替换”= 异或上旧值再异或上新值 = 异或上 旧^新），再更新 a[x]。
//    * 查询：若 (l^u)&1 为 1，输出 0；否则
//        答案 = prefix(u, l&1) xor prefix(l-1, l&1)，
//      其中 prefix(p,w) 是 bit[w] 在位置 p 的前缀异或。
//      注意 l-1 与 l 奇偶性相反，所以前缀函数必须显式接收“要查哪棵树”，
//      不能从 p 的奇偶性反推（这是一个容易写错的点）。
//
//  四、数值范围与边界（无任何 clamp）
//
//  a_i < 2^30，异或不会产生更高位，所以 int（32 位有符号）足够；
//  答案同样 < 2^30，用 %d 输出。l=u 时 (*) 给出答案 = a[l]，公式正好一致；
//  l 与 u 奇偶性不同时答案确实是 0，这是精确结论，不是把负数截断之类的 clamp。
//  下标最大 2e5，i & -i 不会溢出；没有 >=32 位的移位。
//
//  逐子任务覆盖（同一份代码，无特判）：
//    子任务 1 (n,q<=100)        —— O((n+q) log n) 覆盖
//    子任务 2 (<=500, 无修改)    —— 覆盖；无修改时等价于静态前缀异或
//    子任务 3 (<=5000)          —— 覆盖
//    子任务 4 (2e5, 无修改)      —— 覆盖
//    子任务 5 (2e5, 带修改)      —— 覆盖，O(log n)/次
//  空间：2*(n+1)+n 个 int ≈ 3n 个 int，n=2e5 时约 2.3 MiB，远小于 64 MiB。
//
//  复杂度：预处理 O(n log n)，每次操作 O(log n)，总 O((n+q) log n)，空间 O(n)。
// =====================================================================

#include <cstdio>

static const int MAXN = 200005;

int n, q;
int a[MAXN];
int bit[2][MAXN];  // bit[w] 维护下标奇偶性为 w 的元素的 XOR

// bit_update: 在 bit[pos&1] 的位置 pos 上异或 val
static inline void bit_update(int pos, int val) {
    int w = pos & 1;
    for (int i = pos; i <= n; i += i & -i) bit[w][i] ^= val;
}

// bit_prefix: 查询 bit[w] 在下标 [1,pos] 内的异或和（w 必须显式给出）
static inline int bit_prefix(int pos, int w) {
    int res = 0;
    for (int i = pos; i > 0; i -= i & -i) res ^= bit[w][i];
    return res;
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
        bit_update(i, a[i]);
    }
    for (int t = 0; t < q; ++t) {
        int op, x, y;
        scanf("%d %d %d", &op, &x, &y);
        if (op == 1) {
            int delta = a[x] ^ y;  // 旧值 xor 新值
            a[x] = y;
            bit_update(x, delta);
        } else {
            int l = x, u = y;
            if (((l ^ u) & 1) != 0) {
                // 端点奇偶性不同：不存在贡献奇数次的元素，答案为 0
                puts("0");
            } else {
                int w = l & 1;
                printf("%d\n", bit_prefix(u, w) ^ bit_prefix(l - 1, w));
            }
        }
    }
    return 0;
}
