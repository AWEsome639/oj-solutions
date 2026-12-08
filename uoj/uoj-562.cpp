// UOJ #562 【NOI2020】超现实树
// 提交形态：附件仅有 .in/.ans，无 xxx.h + grader.cpp => 标准 IO，需要 main。
//
// 判定模型：
//   A ->* B  <=>  B 由 A 将若干叶子替换为任意树得到
//            <=>  存在单射：A 的根映到 B 的根，A 的内部结点与 B 同掩码一一对应，
//                 A 的叶子映到 B 的任意结点。
//   称集合 S 生长得到的并集 grow(S) 几乎完备 <=> 仅有有限棵树不在其中。
//
// 归约：
//   * 定义"好树"：树上每个点，左/右子树中至多一个的 size > 1
//     引理1 任何非好树都无法生长出好树（好树被嵌入时子结构继承，故反证）。
//     引理2 任何树 T 都可被一棵"高度相同"的好树长出（取一条最深链，链外只挂单点）。
//     => grow(S) 几乎完备  <=>  有限多棵好树不在 grow(S) 中  <=>  可以先把非好树删掉。
//
//   删掉非好树之后，每个点的形态只可能是四类之一：
//     (1) 只有左儿子        -> 递归左儿子
//     (2) 只有右儿子        -> 递归右儿子
//     (3) 有左右儿子且左儿子是单点 -> 递归右儿子
//     (4) 有左右儿子且右儿子是单点 -> 递归左儿子
//   直接推导（B 根为双儿子时，避开集合 D = A_L x A_R 是乘积，因为好树保证每个 pair
//   必有一侧是单点，故条件正好拆成 (3)(4) 两组）：
//     check(S) = check(S1) && check(S2) && check(S3) && check(S4)
//   基例：集合中含单点树（叶子）则直接为真；某一类为空则为假（那一类子树无穷多不可
//   覆盖）。空集合为假。
//
// 复杂度：每个结点在调用树中最多出现一次 => O(sum n + sum m) 时间、O(sum n) 空间。
// 最坏高度 2e6，故递归改为显式栈（单次 DFS 路径可很深），region 用只增不减的 arena。

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

const int MAXNODE = 2100005;   // sum n <= 2e6 (+ 1-based 空指针)
const int MAXWORK = 2 * MAXNODE + 10;  // 每个结点最多贡献 2 个条目

int *Lc, *Rc, *Sz, *Ord, *Stk, *W, *Flo, *Fhi;
char *In = 0;
size_t InPos = 0, InLen = 0;

void readAll(void) {
    size_t cap = 1u << 22, len = 0;
    In = (char *)malloc(cap);
    for (;;) {
        if (len + (1u << 20) + 1 > cap) {
            cap <<= 1;
            In = (char *)realloc(In, cap);
        }
        size_t r = fread(In + len, 1, 1u << 20, stdin);
        len += r;
        if (r < (1u << 20)) break;
    }
    InLen = len;
    InPos = 0;
}

inline int rd(void) {
    while (InPos < InLen && (In[InPos] < '0' || In[InPos] > '9')) ++InPos;
    int x = 0;
    while (InPos < InLen && In[InPos] >= '0' && In[InPos] <= '9') {
        x = x * 10 + (In[InPos] - '0');
        ++InPos;
    }
    return x;
}

// W[0..k) 中放着好树的根；返回 grow 是否几乎完备
bool check(int k) {
    if (k == 0) return false;
    int wtop = k;
    int stop = 0;
    Flo[stop] = 0;
    Fhi[stop] = k;
    ++stop;
    while (stop) {
        --stop;
        const int lo = Flo[stop], hi = Fhi[stop];
        int c0 = 0, c1 = 0, c2 = 0, c3 = 0;
        bool hasleaf = false;
        for (int i = lo; i < hi; ++i) {
            int u = W[i];
            int a = Lc[u], b = Rc[u];
            if (!a && !b) { hasleaf = true; break; }
            if (a && !b) ++c0;
            else if (!a && b) ++c1;
            else {
                if (!Lc[a] && !Rc[a]) ++c2;
                if (!Lc[b] && !Rc[b]) ++c3;
            }
        }
        if (hasleaf) continue;               // 该层含单点树 => 该层恒真
        if (!c0 || !c1 || !c2 || !c3) return false;  // 有类缺失 => 无穷多不可覆盖
        const int p0 = wtop, p1 = p0 + c0, p2 = p1 + c1, p3 = p2 + c2, p4 = p3 + c3;
        int q0 = p0, q1 = p1, q2 = p2, q3 = p3;
        for (int i = lo; i < hi; ++i) {
            int u = W[i];
            int a = Lc[u], b = Rc[u];
            if (a && !b) W[q0++] = a;
            else if (!a && b) W[q1++] = b;
            else {
                if (!Lc[a] && !Rc[a]) W[q2++] = b;
                if (!Lc[b] && !Rc[b]) W[q3++] = a;
            }
        }
        wtop = p4;
        Flo[stop] = p0; Fhi[stop] = p1; ++stop;
        Flo[stop] = p1; Fhi[stop] = p2; ++stop;
        Flo[stop] = p2; Fhi[stop] = p3; ++stop;
        Flo[stop] = p3; Fhi[stop] = p4; ++stop;
    }
    return true;
}

}  // namespace

int main(void) {
    readAll();
    Lc = (int *)malloc(sizeof(int) * MAXNODE);
    Rc = (int *)malloc(sizeof(int) * MAXNODE);
    Sz = (int *)malloc(sizeof(int) * MAXNODE);
    Ord = (int *)malloc(sizeof(int) * MAXNODE);
    Stk = (int *)malloc(sizeof(int) * MAXNODE);
    W = (int *)malloc(sizeof(int) * MAXWORK);
    Flo = (int *)malloc(sizeof(int) * MAXNODE);
    Fhi = (int *)malloc(sizeof(int) * MAXNODE);

    int T = rd();
    for (int tc = 0; tc < T; ++tc) {
        int m = rd();
        int base = 1;   // 结点编号在展平数组中用 1 起（0 表示空）
        int nroots = 0;
        for (int ti = 0; ti < m; ++ti) {
            int n = rd();
            const int b = base;
            for (int i = 0; i < n; ++i) {
                int l = rd(), r = rd();
                Lc[b + i] = l ? b + l - 1 : 0;
                Rc[b + i] = r ? b + r - 1 : 0;
            }
            // 先序，再逆序求子树 size（孩子的编号任意，不能按下标顺序）
            int sp = 0, o = 0;
            Stk[sp++] = b;
            while (sp) {
                int u = Stk[--sp];
                Ord[o++] = u;
                if (Lc[u]) Stk[sp++] = Lc[u];
                if (Rc[u]) Stk[sp++] = Rc[u];
            }
            for (int i = o - 1; i >= 0; --i) {
                int u = Ord[i];
                Sz[u] = 1 + (Lc[u] ? Sz[Lc[u]] : 0) + (Rc[u] ? Sz[Rc[u]] : 0);
            }
            // 好树判定：不存在左右子树 size 均 > 1 的点
            bool good = true;
            for (int i = 0; i < o; ++i) {
                int u = Ord[i];
                if (Lc[u] && Rc[u] && Sz[Lc[u]] > 1 && Sz[Rc[u]] > 1) { good = false; break; }
            }
            if (good) W[nroots++] = b;
            base += n;
        }
        puts(check(nroots) ? "Almost Complete" : "No");
    }
    return 0;
}
