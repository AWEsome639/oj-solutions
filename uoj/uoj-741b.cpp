// UOJ #741 【ZJOI2022】众数
//
// 归约（已对拍）：
//   区间整体加 k 不改变区间内的相对大小，取 y = x - k，对最终众数 x：
//     ans[x] = cnt(x) + max(0, max_{y, 区间 I} (cnt_y(I) - cnt_x(I)))
//   答案 = max_x ans[x]；众数取值集合 = { x : ans[x] == 答案 }（可能不止一个，全部输出）。
//   其中 max_I (cnt_y - cnt_x) 是「a_i==y 记 +1、a_i==x 记 -1、其余 0」的最大子段和。
//
// 根号分治 B = sqrt(n)：
//   ① y 为重值（cnt_y > B）：对每个重值做一遍 O(n) 惰性 Kadane，
//      一次扫描求出所有 x 的 max_I (cnt_y - cnt_x)；重值至多 n/B 个 ⇒ O(n^2/B)。
//   ② y 为轻值（cnt_y <= B）：区间里 y 的出现次数 k 只可能 1..B。
//      枚举 k：pre[i] = 所有「恰含 k 个某值」的区间能取到的最右左端点（再取前缀 max），
//      然后对每个 x 用其出现位置双指针，O(n) 求出全部 x 的候选 ⇒ O(B n)。
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200005;

static int T, n, dn, B, dnPrev;
static int a[MAXN];               // 离散化后的序列（1..n，取值 1..dn）
static int raw[MAXN];             // 原始值（排序去重后即各值的输出顺序）
static int cntv[MAXN];            // cntv[x] = 值 x 的出现次数
static int rkv[MAXN];             // rkv[i] = i 是其同值出现序列中的第几个（1 起）
static int ansv[MAXN];            // ans[x]
static int flatArr[MAXN];         // 所有出现位置按「值」分组连续存放（0 起）
static int ocStart[MAXN];         // ocStart[x] = 值 x 在 flatArr 中的起始下标
static int rpIdx[MAXN];           // rpIdx[i] = ocStart[a[i]] + rkv[i]（i 在 flatArr 中的下标 + 1）
static int pre[MAXN];             // 轻值部分：pre[i]（已做前缀 max）
static int tag[MAXN];             // 重值部分：tag[i] = -P_v(i)

static int readInt() {            // 快读
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return sgn * x;
}

static void solveCase() {
    n = readInt();
    if (n < 2 || n > MAXN - 2) abort();                 // 结构参数兜底：2 <= n <= 2e5
    for (int i = 1; i <= n; i++) { a[i] = readInt(); raw[i] = a[i]; }

    // 离散化到 1..dn（值域 1e9），顺带建出现序列（下标一律 1..dn / 1..n）
    sort(raw + 1, raw + n + 1);
    dn = int(unique(raw + 1, raw + n + 1) - raw - 1);
    for (int x = 1; x <= dnPrev; x++) cntv[x] = 0;
    for (int i = 1; i <= n; i++) {
        int x = int(lower_bound(raw + 1, raw + dn + 1, a[i]) - raw);
        if (x < 1 || x > dn) abort();
        a[i] = x;
        cntv[x]++;
    }
    ocStart[1] = 0;
    for (int x = 2; x <= dn; x++) ocStart[x] = ocStart[x - 1] + cntv[x - 1];
    for (int x = 1; x <= dn; x++) cntv[x] = 0;          // 复用为「已放入个数」
    for (int i = 1; i <= n; i++) {
        int x = a[i];
        rkv[i] = ++cntv[x];
        flatArr[ocStart[x] + rkv[i] - 1] = i;
    }
    for (int x = 1; x <= dn; x++) ansv[x] = cntv[x];    // k = 0 的平凡候选
    B = max(1, int(sqrt(double(n))));
    for (int i = 1; i <= n; i++) rpIdx[i] = ocStart[a[i]] + rkv[i];

    // ---------- ① 重值作 +1 侧：惰性 Kadane ----------
    // 固定 v：tag[i] = -P_v(i)。对 -1 侧 u 的出现位置 p：
    //   区间 [q+1, p-1] 的和 = (P_v(p-1) - P_u(p-1)) + (P_u(q) - P_v(q))，
    //   故 ans[u] 候选 = cnt_u + (P_v(p-1) - P_u(p-1)) + max_{q<p}(P_u(q) - P_v(q))。
    for (int v = 1; v <= dn; v++) {
        if (cntv[v] <= B) continue;
        for (int i = 1; i <= n; i++) tag[i] = 0;
        for (int t = 0; t < cntv[v]; t++) tag[flatArr[ocStart[v] + t]] = -1;
        for (int i = 1; i <= n; i++) tag[i] += tag[i - 1];          // tag[i] = -P_v(i)
        const int cv = cntv[v], tn = tag[n];
        for (int u = 1; u <= dn; u++) {
            const int cu = cntv[u], s = ocStart[u];
            int c = 0, mx = 0, best = ansv[u];
            for (int t = 0; t < cu; t++) {
                int p = flatArr[s + t];
                int cand = cu + cv - c + (tn - tag[p - 1]) + mx;
                if (cand > best) best = cand;
                c++;
                if (c + tag[p] > mx) mx = c + tag[p];
            }
            if (mx + cv > best) best = mx + cv;                     // 右端取到 n
            ansv[u] = best;
        }
    }

    // ---------- ② 轻值作 +1 侧：枚举 k + pre 前缀 max + 双指针 ----------
    int maxcur = 0;
    for (int x = 1; x <= dn; x++)
        if (cntv[x] <= B && cntv[x] > maxcur) maxcur = cntv[x];
    for (int k = 1; k <= maxcur; k++) {
        // pre[i] = max_{j<=i} (第 j 个位置往前数第 k 个同值位置)
        //        = 前缀 max 的「最右左端点」，即 [pre[i], j] 恰含 k 个 a[j]。
        int mx = -1;
        pre[0] = -1;
        for (int i = 1; i <= n; i++) {
            int t = rkv[i] - k;
            if (t >= 0) { int v = flatArr[rpIdx[i] - k]; if (v > mx) mx = v; }
            pre[i] = mx;
        }
        for (int u = 1; u <= dn; u++) {
            const int cu = cntv[u], s = ocStart[u];
            if (k + cu <= ansv[u]) continue;   // 候选 <= k + cu，可安全跳过
            int res = 0, tot = 0, best = ansv[u];
            for (int t = 0; t < cu; t++) {
                int p = flatArr[s + t];
                int L = pre[p - 1];
                if (L < 0) { res++; continue; }
                while (tot < cu && flatArr[s + tot] < L) tot++;
                int cand = k + cu - res + tot;              // = k + cu - cnt_u([L, p-1])
                if (cand > best) best = cand;
                res++;
            }
            if (pre[n] >= 0) {                              // 最后一段直到 n
                int L = pre[n];
                while (tot < cu && flatArr[s + tot] < L) tot++;
                int cand = k + cu - res + tot;
                if (cand > best) best = cand;
            }
            ansv[u] = best;
        }
    }

#ifdef DUMP_ANS
    for (int x = 1; x <= dn; x++) fprintf(stderr, "%d %d\n", raw[x], ansv[x]);
#endif

    // ---------- 输出：先答案，再升序输出所有取到答案的值 ----------
    int bestans = 0;
    for (int x = 1; x <= dn; x++) if (ansv[x] > bestans) bestans = ansv[x];
    printf("%d\n", bestans);
    for (int x = 1; x <= dn; x++)
        if (ansv[x] == bestans) printf("%d\n", raw[x]);
    dnPrev = dn;
}

int main() {
    T = readInt();
#ifdef DUMP_ANS
    if (T < 1) abort();                                 // 对拍时允许拼接大批用例
#else
    if (T < 1 || T > 20) abort();                       // 1 <= T <= 20
#endif
    while (T--) solveCase();
    return 0;
}
