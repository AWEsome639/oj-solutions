// UOJ 584  Bob 喜欢字符串
// 答：区间 [l,r] 内本质不同“优美串”(S=PP) 的个数。
// 模型：优美串 <-> 平方串；不同 P 给出不同 PP => 本质不同优美的串 = 本质不同平方串。
//       对每个不同的 P 记录“结束位置 <= r 的最晚一次出现起点”，
//       则 S 计入 [l,r]  <=>  该起点 >= l。按右端点扫描 + 树状数组。
// 复杂度：Theta(n^2) 次哈希比对 + O(出现次数 log n)。对小数据/出现次数少的组正确，
//        n=2e5 且串高度周期时超时 —— 不是满分解，见 uoj-584.md。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <unordered_map>

typedef unsigned long long u64;

static const int MAXN = 200000 + 5;

static int n, q;
static char T[MAXN];
static u64 pw1[MAXN], pw2[MAXN], h1[MAXN], h2[MAXN];
static const u64 B1 = 1000003ull, B2 = 1000033ull;

static inline u64 gh1(int l, int len) { return h1[l + len] - h1[l] * pw1[len]; }
static inline u64 gh2(int l, int len) { return h2[l + len] - h2[l] * pw2[len]; }

static inline u64 aval(u64 x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 33; return x; }

// ---- 树状数组：位置 -> 有多少个“当前值”落在此处 ----
static int bit[MAXN];
static inline void badd(int p, int v) { for (; p <= n; p += p & -p) bit[p] += v; }
static inline int bsum(int p) { int s = 0; for (; p > 0; p -= p & -p) s += bit[p]; return s; }

struct Q { int l, r, id; };

int main(void) {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    if (n < 1 || n > 200000 || q < 1 || q > 200000) { fprintf(stderr, "bad n/q\n"); abort(); }
    if (scanf("%s", T) != 1) return 0;
    if ((int)strlen(T) != n) { fprintf(stderr, "bad |T|\n"); abort(); }
    for (int i = 0; i < n; i++)
        if (T[i] < 'a' || T[i] > 'z') { fprintf(stderr, "bad char\n"); abort(); }

    pw1[0] = pw2[0] = 1;
    for (int i = 1; i <= n; i++) { pw1[i] = pw1[i - 1] * B1; pw2[i] = pw2[i - 1] * B2; }
    for (int i = 0; i < n; i++) {
        h1[i + 1] = h1[i] * B1 + (u64)(T[i] - 'a' + 1);
        h2[i + 1] = h2[i] * B2 + (u64)(T[i] - 'a' + 1);
    }

    std::vector<Q> qs(q);
    for (int i = 0; i < q; i++) {
        int l, r;
        if (scanf("%d %d", &l, &r) != 2) return 0;
        if (!(1 <= l && l <= r && r <= n)) { fprintf(stderr, "bad query\n"); abort(); }
        qs[i].l = l; qs[i].r = r; qs[i].id = i;
    }
    std::vector<int> ord(q);
    for (int i = 0; i < q; i++) ord[i] = i;
    std::sort(ord.begin(), ord.end(), [&](int a, int b) { return qs[a].r < qs[b].r; });

    std::unordered_map<u64, int> id;              // (根串内容,|P|) -> 编号
    id.reserve(1 << 16);
    std::vector<int> cur;                          // 当前最晚起点(1-based)
    std::vector<int> ans(q, 0);
    int tot = 0;

    int qp = 0;
    for (int e = 0; e < n; e++) {                  // e = 0-based 右端点
        int kmax = (e + 1) / 2;                    // 根长 k，2k <= e+1
        for (int k = 1; k <= kmax; k++) {
            int i = e - 2 * k + 1;                 // 0-based 起点
            if (i < 0) abort();
            if (gh1(i, k) != gh1(i + k, k)) continue;
            if (gh2(i, k) != gh2(i + k, k)) continue;
            u64 key = aval(gh1(i, k) ^ aval(gh2(i, k) + 0x9e3779b97f4a7c15ull) ^ ((u64)k * 0xd6e8feb86659fd93ull));
            int nid;
            std::unordered_map<u64, int>::iterator it = id.find(key);
            if (it == id.end()) {
                nid = tot++;
                if (tot > 2 * n + 2) { fprintf(stderr, "distinct squares > 2n\n"); abort(); }
                id.emplace(key, nid);
                cur.push_back(0);
            } else nid = it->second;
            int pos = i + 1;                       // 1-based 起点
            if (cur[nid]) badd(cur[nid], -1);
            badd(pos, 1);
            cur[nid] = pos;
        }
        while (qp < q && qs[ord[qp]].r == e + 1) {
            int idx = ord[qp++];
            int l = qs[idx].l;
            ans[idx] = tot - bsum(l - 1);
        }
    }
    if (qp != q) { fprintf(stderr, "missed queries\n"); abort(); }
    {
        char *buf = (char *)malloc((size_t)q * 12 + 16);
        if (!buf) abort();
        size_t p = 0;
        for (int i = 0; i < q; i++) {
            int v = ans[i];
            char t[12]; int tl = 0;
            if (!v) t[tl++] = '0';
            while (v) { t[tl++] = (char)('0' + v % 10); v /= 10; }
            while (tl) buf[p++] = t[--tl];
            buf[p++] = '\n';
        }
        fwrite(buf, 1, p, stdout);
        free(buf);
    }
    return 0;
}
