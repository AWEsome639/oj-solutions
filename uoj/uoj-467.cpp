// UOJ #467 【ZJOI2019】线段树
// 传统 IO 题（无 grader / 无 checker）。输出：每次 2 类询问，答案对 998244353 取模。
//
// 记 f[u] = P(tag[u]=1)，G[u] = P(根..u 的链上存在 tag=1 的点)。
// 每棵线段树等概率地复制出「改 / 不改」两棵，故 k 次 1 类操作后共 2^k 棵等概率树，
// 答案 = 2^k * sum_u f[u]。
//
// 伪代码的 PUSHDOWN 是条件赋值：仅当 tag[Node]=1 时把两个儿子置 1 再把 Node 清 0。
// 由此「不交儿子」（D 类）在操作生效时 tag[u] := flag ∨ 旧tag[u]，flag 指「根..父 p 上有标记」，
// 于是 P(tag[u] 生效后为 1) = G[u]；而 G[u] 在生效前后都等于 G[u]（不变）。四类转移：
//
//   A（完全覆盖）：f <- (1+f)/2 ；整棵子树 G <- (1+G)/2   （生效则 a 有标记，子树任一点 G 必为 1）
//   B（部分覆盖，被 pushdown 下行）：f <- f/2 ；G <- G/2 （生效则根..u 全被清空）
//   D（B 的不交儿子）：f <- (f+G[u])/2 ；G 不变
//   其余（A 子树 / D 子树 / 不相干处）：f、G 都不变
//
// 数据结构：A 的「整棵子树 G <- (1+G)/2」用挂在树节点上的 affine 懒标记维护，
// 一次操作只递归访问 O(log n) 个节点（即伪代码的访问集合），每点 O(1) 处理。
#include <cstdio>
#include <vector>

namespace {

const int MOD = 998244353;
const int INV2 = 499122177;  // 2^{-1} mod MOD

inline int addmod(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }
inline int submod(int a, int b) { int s = a - b; if (s < 0) s += MOD; return s; }
inline int mulmod(int a, int b) { return (int)((long long)a * b % MOD); }

int nodes = 0;
std::vector<int> L, R, lc, rc, fval, gval, pendM, pendA;
int total = 0;  // sum_u f[u] mod MOD
int pow2k = 1;  // 2^k mod MOD

int build(int l, int r) {
    int id = ++nodes;
    L[id] = l; R[id] = r; fval[id] = 0; gval[id] = 0;
    pendM[id] = 1; pendA[id] = 0;
    if (l == r) return id;
    int mid = (l + r) >> 1;
    lc[id] = build(l, mid);
    rc[id] = build(mid + 1, r);
    return id;
}

// 把 affine (m,b) 作用到 c 上：c 自身的 G 与它给后代的 pending 一起更新
inline void applyTo(int c, int m, int b) {
    gval[c] = addmod(mulmod(m, gval[c]), b);
    pendM[c] = mulmod(m, pendM[c]);
    pendA[c] = addmod(mulmod(m, pendA[c]), b);
}

inline void push(int v) {
    if (pendM[v] != 1 || pendA[v] != 0) {
        applyTo(lc[v], pendM[v], pendA[v]);
        applyTo(rc[v], pendM[v], pendA[v]);
        pendM[v] = 1; pendA[v] = 0;
    }
}

// 复刻题面伪代码的访问集合，同时按 A/B/D 三类就地更新
void modify(int v, int ql, int qr) {
    if (R[v] < ql || qr < L[v]) {  // D：与询问区间不交（父亲是 B 类）
        int nf = mulmod(addmod(fval[v], gval[v]), INV2);
        total = addmod(total, submod(nf, fval[v]));
        fval[v] = nf;
        return;
    }
    if (ql <= L[v] && R[v] <= qr) {  // A：完全覆盖
        gval[v] = mulmod(addmod(gval[v], 1) % MOD, INV2);
        pendM[v] = mulmod(INV2, pendM[v]);
        pendA[v] = addmod(mulmod(INV2, pendA[v]), INV2);
        int nf = mulmod(addmod(fval[v], 1) % MOD, INV2);
        total = addmod(total, submod(nf, fval[v]));
        fval[v] = nf;
        return;
    }
    // B：部分覆盖
    int nf = mulmod(fval[v], INV2);
    total = addmod(total, submod(nf, fval[v]));
    fval[v] = nf;
    gval[v] = mulmod(gval[v], INV2);
    push(v);
    modify(lc[v], ql, qr);
    modify(rc[v], ql, qr);
}

}  // namespace

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int cap = 2 * n + 3;  // [1,n] 按题面分裂恰有 2n-1 个节点
    L.assign(cap, 0); R.assign(cap, 0);
    lc.assign(cap, 0); rc.assign(cap, 0);
    fval.assign(cap, 0); gval.assign(cap, 0);
    pendM.assign(cap, 1); pendA.assign(cap, 0);

    build(1, n);

    for (int qi = 0; qi < m; ++qi) {
        int op;
        if (scanf("%d", &op) != 1) break;
        if (op == 1) {
            int ql, qr;
            if (scanf("%d %d", &ql, &qr) != 2) break;
            modify(1, ql, qr);
            pow2k = addmod(pow2k, pow2k);  // 2^k
        } else {
            printf("%d\n", mulmod(total, pow2k));
        }
    }
    return 0;
}
