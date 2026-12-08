// UOJ #152 【UR #10】汉诺塔
// 提交形态：完整程序（非交互，special judge 构造题，输出任意合法操作序列）
//
// 做法：分治 + “保护性辅助柱”。
//   记 G(S, src, dst, aux)：把 src 上恰好 |S| 块（S 为连续值域 [lo,hi]）排成
//   dst 上从顶到底 lo,lo+1,...,hi，且 src/aux 清空（aux 底部允许有更早压入、
//   永不触碰的“被保护”圆盘）。
//   1) 把 S 从 src 全部弹出：大的一半 Hi 压 aux、小的一半 Lo 压 dst；   |S| 步
//   2) 把 Lo 从 dst 倒回 src（dst 恢复成只有底部保护内容）；          |Lo| 步
//   3) 递归 G(Hi, aux->dst, 以 src 作辅助)；  4) 递归 G(Lo, src->dst, 以 aux 作辅助)
//   递推 C(m) = m + floor(m/2) + C(ceil m/2) + C(floor m/2) = O(m log m)。
//   n = 10^4 时约 2.0e5 步，远小于 10^6 上限。
#include <cstdio>
#include <vector>

namespace {

int n;
std::vector<int> peg[3];          // peg[p] 末尾为栈顶
std::vector<int> outA, outB;      // 记录操作（0-based，输出时 +1）

inline void moveTop(int a, int b) {
    outA.push_back(a);
    outB.push_back(b);
    peg[b].push_back(peg[a].back());
    peg[a].pop_back();
}

// 把值域 [lo, hi] 的圆盘从 src 排到 dst（顶 = lo），aux 为辅助柱。
void sortRange(int lo, int hi, int src, int dst, int aux) {
    int m = hi - lo + 1;
    if (m <= 0) return;                          // 保险：n>=1 时不会走到
    if (m == 1) { moveTop(src, dst); return; }
    int mid = lo + m / 2 - 1;     // Lo = [lo, mid]，Hi = [mid+1, hi]
    // 1) 分离：大的一半去 aux，小的一半去 dst
    for (int i = 0; i < m; ++i) {
        if (peg[src].back() > mid) moveTop(src, aux);
        else                       moveTop(src, dst);
    }
    // 2) 小的那半倒回 src，把 dst 让出来
    for (int i = lo; i <= mid; ++i) moveTop(dst, src);
    // 3) 大的那半排到 dst 上（底部），src 作辅助（Lo 被压在底部保护区）
    sortRange(mid + 1, hi, aux, dst, src);
    // 4) 小的那半再排到 dst 顶上
    sortRange(lo, mid, src, dst, aux);
}

}  // namespace

int main() {
    if (scanf("%d", &n) != 1) return 0;
    peg[0].reserve(n);
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) return 0;   // a[0] 是柱子最上面那块
    }
    for (int i = n - 1; i >= 0; --i) peg[0].push_back(a[i]);  // 末尾为栈顶
    a.clear();
    outA.reserve(300000);
    outB.reserve(300000);

    sortRange(1, n, 0, 2, 1);     // 全部排到 3 号柱，顶为 1

    int k = (int)outA.size();
    char buf[64];
    int len = snprintf(buf, sizeof(buf), "%d\n", k);
    fwrite(buf, 1, (size_t)len, stdout);
    for (int i = 0; i < k; ++i) {
        len = snprintf(buf, sizeof(buf), "%d %d\n", outA[i] + 1, outB[i] + 1);
        fwrite(buf, 1, (size_t)len, stdout);
    }
    return 0;
}
