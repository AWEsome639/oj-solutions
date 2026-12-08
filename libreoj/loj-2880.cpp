// LibreOJ #2880 「JOISC 2014 Day3」稻草人 (Scarecrows)
//
// 计数：无序对 (a,b)（a 左下、b 右上）使得开矩形 (x_a,x_b) x (y_a,y_b) 内无点。
//
// 做法：按 x 排序后 CDQ 分治（对 x 下标区间分治，归并按 y 排序）。
// 一次「跨区间」计数只针对 a 在左半 L、b 在右半 R 的对子，条件是
//   (L) 不存在 k∈L: x_k>x_a 且 y_a<y_k<y_b
//   (R) 不存在 k∈R: x_k<x_b 且 y_a<y_k<y_b
//
// 记
//   A(a) = min{ y_k : k∈L, x_k>x_a, y_k>y_a }   (不存在则 +inf)
//   B(b) = max{ y_k : k∈R, x_k<x_b, y_k<y_b }   (不存在则 -inf)
// 则 (L) <=> y_b < A(a)，(R) <=> B(b) < y_a。故跨区间合法对
//   <=>  B(b) < y_a < y_b < A(a)                     (*)
//
// 关键结构（左半“阶梯链”）：对阈值 Y，令
//   Chain(Y) = { a∈L : y_a<Y 且 L 内部无 k 在 a 右侧、y 落在 (y_a,Y) }
// 1) Chain(Y) 按 x 升序时 y 严格降序（若 a 在 a' 左侧而 y_a<y_{a'}，则 a' 会
//    挡住 a，因为 y_a<y_{a'}<Y）——是阶梯。
// 2) 按 y 升序把 L 的点插入（阈值 Y 单调增），插入 c 时它恰好挡住并弹掉
//    chain 中所有 x<x_c 的元素；阶梯上它们是栈顶连续一段，故用单调栈即可，
//    总摊还 O(|L|)。
// 3) 于是 (*) 的左半条件 = “a 在当前栈里”，而 B(b)<y_a 因为栈内 y 升序
//    （栈底 y 小、栈顶 y 大），就是“栈内 y>B(b) 的个数”，即
//    size - upper_bound(B(b))，二分 O(log)。
// 4) B(b) 也 O(|R|)：R 已按 y 升序，对 b 求“x 更小者中 y 最大值”，等价于
//    “y 序上最近的、x 更小的前驱”；用 x 递增的单调栈，弹掉 x>x_b 的即可
//    （被弹者永远不可能是更晚查询的答案：弹它的那个点 index 更大、x 更小）。
//
// 复杂度：O(n log^2 n) 时间（每层一次 y 归并 O(len) + 每个 b 一次二分 O(log)），
//         O(n) 空间。答案最大 C(n,2) ~ 2e10，用 long long。

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200005;

static int n;
static int px[MAXN], py[MAXN];   // 按 x 升序排列后的坐标
static int yord[MAXN];           // yord[l..r] = 区间 [l,r] 内的点，按 y 升序
static int tmpb[MAXN];           // 归并缓冲

static int stkX[MAXN], stkY[MAXN];   // 求 B(b) 用的单调栈（x 升序）
static int chX[MAXN], chY[MAXN];     // 左半阶梯链（x 降序 / y 升序，栈底->栈顶）
static int bB[MAXN];                 // bB[j] = B(yord[j])，仅对右半位置有效

static long long ans = 0;

static void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);

    // ---- 1) 右半每个 b 的 B(b) ----
    // yord[mid+1..r] 已按 y 升序；栈内保持 x 递增（栈底->栈顶）。
    {
        int sp = 0;
        for (int j = mid + 1; j <= r; ++j) {
            int b = yord[j];
            while (sp > 0 && stkX[sp - 1] > px[b]) --sp;
            bB[j] = (sp == 0) ? -1 : stkY[sp - 1];   // 坐标 >=0，-1 即 -inf
            stkX[sp] = px[b];
            stkY[sp] = py[b];
            ++sp;
        }
    }

    // ---- 2) 按 y 归并两半，同时维护左半阶梯链并统计 ----
    int i = l, j = mid + 1, k = l, cs = 0;
    long long add = 0;
    while (i <= mid && j <= r) {
        if (py[yord[i]] < py[yord[j]]) {          // 左半点 a 进入阈值
            int a = yord[i++];
            while (cs > 0 && chX[cs - 1] < px[a]) --cs;   // 被 a 挡住的 x 更小者
            chX[cs] = px[a];
            chY[cs] = py[a];
            ++cs;
            tmpb[k++] = a;
        } else {                                   // 右半点 b 作为右上角查询
            int bj = j++;
            int b = yord[bj];
            int pos = (int)(upper_bound(chY, chY + cs, bB[bj]) - chY);
            add += (long long)(cs - pos);          // 链上 y > B(b) 的个数
            tmpb[k++] = b;
        }
    }
    while (i <= mid) {                             // 之后不再有查询，链可不维护
        tmpb[k++] = yord[i++];
    }
    while (j <= r) {
        int bj = j++;
        int b = yord[bj];
        int pos = (int)(upper_bound(chY, chY + cs, bB[bj]) - chY);
        add += (long long)(cs - pos);
        tmpb[k++] = b;
    }
    ans += add;
    for (int t = l; t <= r; ++t) yord[t] = tmpb[t];
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    vector<pair<int, int> > vp;
    vp.reserve((size_t)n);
    for (int t = 0; t < n; ++t) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        vp.push_back(make_pair(x, y));
    }
    sort(vp.begin(), vp.end());       // 按 x 升序（x 互不相同）
    for (int t = 0; t < n; ++t) {
        px[t] = vp[(size_t)t].first;
        py[t] = vp[(size_t)t].second;
        yord[t] = t;
    }
    if (n >= 2) cdq(0, n - 1);
    printf("%lld\n", ans);
    return 0;
}
