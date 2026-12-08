// UOJ #33 【UR #2】树上GCD
// 标准 IO（附件只有 ex_gcd*.in/out，无 .h/grader.cpp）=> 必须有 main
//
// cnt[d] = #{(u,v): u<v, d | gcd(d(u,a), d(v,a))}, a=LCA(u,v)
//   <=> d | dist(a,u) 且 d | dist(a,v)   (gcd(0,x)=x, 0 是任何数的倍数)
//   <=> dep(u) ≡ dep(v) ≡ dep(a) (mod d)
// ans[i] = cnt[i] - sum_{k>=2} ans[i*k]     (倍数容斥 / Dirichlet 后缀差分)
//
// cnt[d] 的两种算法按 d 根号分治：
//   d <= B : DFS 前序前缀计数数组（深度 mod d），O(1) 拿到子树内指定余数个数 ->
//            cnt[d] = sum_a C(M_a,2) - sum_{u!=root} C(N_u,2)
//            M_a = 子树内 dep ≡ dep(a) (mod d) 的个数
//            N_u = 子树内 dep ≡ dep(par(u)) (mod d) 的个数
//   d >  B : 祖先对用 depth 直方图 O(maxdep/d) 求和（sum_v floor(dep(v)/d)）；
//            跨子树对用「长链剖分共享深度直方图」+ 枚举倍数，
//            只处理次大孩子高度 h2(a) >= d-1 的结点（否则跨对必为 0）。
//
// 显式 include 每个用到的类型（规则 1）
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 200005;

static int n;
static int par_[MAXN], dep_[MAXN], hgt_[MAXN], hv_[MAXN], siz_[MAXN];
static int head_[MAXN], nxt_[MAXN];      // 孩子链表 (CSR by linked list)
static int tin_[MAXN], ord_[MAXN];
static int pool_[MAXN];                  // 长链共享直方图内存池
static int pos_[MAXN];                   // 每个结点直方图在 pool 中的起点
static int *f_[MAXN];                    // f[u][t] = 子树 u 内离 u 距离为 t 的点数

static long long cnt_[MAXN];             // cnt_[d]
static long long ans_[MAXN];

// 小 d 部分的临时数组
static int e0_[MAXN], e1_[MAXN];
static int endHead_[MAXN], endNxt_[MAXN];
static int ctr_[512];

static inline long long C2(long long x) { return x * (x - 1) / 2; }

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 2; i <= n; ++i) {
        if (scanf("%d", &par_[i]) != 1) return 0;
    }
    for (int i = 2; i <= n; ++i) dep_[i] = dep_[par_[i]] + 1;
    int maxdep = 0;
    for (int i = 1; i <= n; ++i)
        if (dep_[i] > maxdep) maxdep = dep_[i];

    // 孩子链表
    for (int i = 1; i <= n; ++i) head_[i] = 0;
    for (int i = 2; i <= n; ++i) { nxt_[i] = head_[par_[i]]; head_[par_[i]] = i; }

    // 高度 / 长链孩子 / 子树大小：p_i < i ⇒ 逆序即孩子先于父亲
    for (int u = n; u >= 1; --u) {
        int best = -1, bc = 0, sz = 1;
        for (int c = head_[u]; c; c = nxt_[c]) {
            sz += siz_[c];
            if (hgt_[c] > best) { best = hgt_[c]; bc = c; }
        }
        siz_[u] = sz;
        hv_[u] = bc;
        hgt_[u] = bc ? best + 1 : 0;
    }

    // 前序 + tin（子树在序上是连续段）
    {
        int pos = 0, sp = 0;
        static int stk[MAXN];
        stk[sp++] = 1;
        while (sp) {
            int u = stk[--sp];
            tin_[u] = pos; ord_[pos++] = u;
            for (int c = head_[u]; c; c = nxt_[c]) stk[sp++] = c;
        }
    }

    // 长链剖分内存布局：长孩子紧接父亲（f[u]+1 == f[hv[u]]），链头开新块
    {
        int tot = 0;
        for (int u = 1; u <= n; ++u) {
            if (u == 1 || hv_[par_[u]] != u) { pos_[u] = tot; tot += hgt_[u] + 1; }
            else pos_[u] = pos_[par_[u]] + 1;
        }
    }
    for (int u = 1; u <= n; ++u) f_[u] = pool_ + pos_[u];

    // 阈值：小 d 用 O(n) 一遍，大 d 用直方图倍数枚举
    int B = 100;
    if (B > maxdep) B = maxdep;
    if (B < 1) B = 1;
    if (B > 500) B = 500;

    // 填直方图（顺便在大 d 阶段就地统计跨子树对）
    // 关键：此刻 f_[hv] == f_[u]+1 还没被轻孩子的贡献覆盖，读它才干净。
    for (int u = n; u >= 1; --u) {
        int *fu = f_[u];
        int hv = hv_[u];
        fu[0] = 1;
        if (B < maxdep) {
            int h1 = -1, h2 = -1;
            for (int c = head_[u]; c; c = nxt_[c]) {
                int hc = hgt_[c];
                if (hc >= h1) { h2 = h1; h1 = hc; }
                else if (hc > h2) { h2 = hc; }
            }
            if (h2 >= B) {
                for (int d = B + 1; d <= h2 + 1; ++d) {
                    long long sum = 0, cross = 0;
                    for (int c = head_[u]; c; c = nxt_[c]) {
                        int hc = hgt_[c];
                        if (hc < d - 1) continue;
                        int *fc = (c == hv) ? (fu + 1) : f_[c];
                        long long x = 0;
                        for (int t = d - 1; t <= hc; t += d) x += fc[t];
                        cross += sum * x;
                        sum += x;
                    }
                    cnt_[d] += cross;
                }
            }
        }
        for (int c = head_[u]; c; c = nxt_[c]) {
            if (c == hv) continue;                     // 长孩子的数组已被共享
            int *fc = f_[c], hc = hgt_[c];
            for (int t = 0; t <= hc; ++t) fu[t + 1] += fc[t];
        }
    }

    // ---------- 小 d: d <= B ----------
    // endHead_[k] = 所有 tout+1 == k 的结点（子树叶段在 k-1 结束）
    for (int k = 0; k <= n; ++k) endHead_[k] = 0;
    for (int u = 1; u <= n; ++u) {
        int k = tin_[u] + siz_[u];                    // tout+1
        endNxt_[u] = endHead_[k]; endHead_[k] = u;
    }

    for (int d = 1; d <= B; ++d) {
        for (int r = 0; r < d; ++r) ctr_[r] = 0;
        long long tot = 0;
        for (int k = 0; k < n; ++k) {
            // 先结算在 k-1 处结束的子树
            for (int u = endHead_[k]; u; u = endNxt_[u]) {
                int r0 = dep_[u] % d;
                int M = ctr_[r0] - e0_[u];
                tot += C2(M);
                if (u != 1) {
                    int r1 = (dep_[u] - 1 + d) % d;
                    int N = ctr_[r1] - e1_[u];
                    tot -= C2(N);
                }
            }
            int u = ord_[k];
            int r0 = dep_[u] % d;
            int r1 = (dep_[u] - 1 + d) % d;
            e0_[u] = ctr_[r0];
            e1_[u] = ctr_[r1];
            ctr_[r0]++;
        }
        // 收尾 k == n
        for (int u = endHead_[n]; u; u = endNxt_[u]) {
            int r0 = dep_[u] % d;
            int M = ctr_[r0] - e0_[u];
            tot += C2(M);
            if (u != 1) {
                int r1 = (dep_[u] - 1 + d) % d;
                int N = ctr_[r1] - e1_[u];
                tot -= C2(N);
            }
        }
        cnt_[d] = tot;
    }

    // ---------- 大 d: d > B ----------
    if (B < maxdep) {
        // 深度后缀计数：sufc[t] = #{v: dep(v) >= t}
        static int depCnt[MAXN];
        for (int i = 0; i <= maxdep + 1; ++i) depCnt[i] = 0;
        for (int i = 1; i <= n; ++i) depCnt[dep_[i]]++;
        static long long sufc[MAXN];
        sufc[maxdep + 1] = 0;
        for (int t = maxdep; t >= 0; --t) sufc[t] = sufc[t + 1] + depCnt[t];

        // 祖先对: sum_v floor(dep(v)/d) = sum_{k>=1} #{v: dep(v) >= k*d}
        for (int d = B + 1; d <= maxdep; ++d) {
            long long tot = 0;
            for (int t = d; t <= maxdep; t += d) tot += sufc[t];
            cnt_[d] += tot;                 // 跨子树对已在填直方图时累加过
        }
    }

    // ---------- 倍数容斥 ----------
    for (int i = maxdep; i >= 1; --i) {
        long long s = cnt_[i];
        for (int j = i + i; j <= maxdep; j += i) s -= ans_[j];
        ans_[i] = s;
    }

    // 输出 n-1 行
    {
        static char obuf[1 << 22];
        int olen = 0;
        for (int i = 1; i <= n - 1; ++i) {
            long long v = (i <= maxdep) ? ans_[i] : 0LL;
            char tmp[24];
            int tl = 0;
            if (v == 0) tmp[tl++] = '0';
            else {
                while (v > 0) { tmp[tl++] = (char)('0' + (int)(v % 10)); v /= 10; }
            }
            while (tl > 0) obuf[olen++] = tmp[--tl];
            obuf[olen++] = '\n';
            if (olen > (1 << 22) - 64) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        }
        fwrite(obuf, 1, olen, stdout);
    }
    return 0;
}
