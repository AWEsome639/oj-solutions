// UOJ #805【UR #25】设计草图
// 统计“有希望合法”的区间数（'?' 可任意替换）。
//
// 结论（对长度 ≤8 全部串穷举验证过）：区间 [l,r] 合法 ⟺
//   ① r-l+1 偶
//   ② b[l-1] ≤ min_{k∈[l,r]} b[k]        其中 b 为把 '?' 当 '(' 的前缀和
//   ③ d[r]   ≤ min_{j∈[l-1,r-1]} d[j]    其中 d 为把 '?' 当 ')' 的前缀和
// 令 x=l-1，则对固定 r，① 条件给 x 的奇偶，② 给上界，③ 给下界 x≥L(r)（上一个 d 更小的位置 +1）。
// 扫描 r，用单调栈维护所有满足 ② 的 x（即 x 是 b 在 [x,r] 上的弱最小值），
// 站内位置递增、b 值弱递增；每次弹掉 b[x]=b[r-1] 的栈顶，查询位置 ≥L(r) 且同奇偶的个数。
// 栈内按位置有序，二分找下界，配合自底向上的奇偶前缀计数 O(log n) 查询。总 O(n log n)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    static char buf[1000005];
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    int n = (int)strlen(buf);
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r' || buf[n - 1] == ' ')) buf[--n] = 0;
    if (n <= 0) { printf("0\n"); return 0; }

    static int b[1000005], d[1000005];
    static int dstack[1000005];   // d 的单调栈（求“上一个严格更小”）
    static int pos[1000005];      // b 栈：位置（递增）
    static int bval[1000005];     // b 栈：对应的 b 值（弱递增）
    static int c0[1000005], c1[1000005];  // 自底向上的奇偶累计计数

    b[0] = d[0] = 0;
    for (int i = 1; i <= n; ++i) {
        b[i] = b[i - 1] + (buf[i - 1] == ')' ? -1 : 1);
        d[i] = d[i - 1] + (buf[i - 1] == '(' ? 1 : -1);
    }

    long long ans = 0;
    int sz = 0;        // b 栈大小
    int dt = 0;        // d 栈大小
    for (int r = 1; r <= n; ++r) {
        // ---- 维护 b 栈 S_r ----
        if (r == 1) {
            if (b[0] <= b[1]) { pos[0] = 0; bval[0] = b[0]; c0[0] = 1; c1[0] = 0; sz = 1; }
        } else if (b[r] > b[r - 1]) {
            pos[sz] = r - 1; bval[sz] = b[r - 1];
            c0[sz] = (sz ? c0[sz - 1] : 0) + (((r - 1) & 1) == 0 ? 1 : 0);
            c1[sz] = (sz ? c1[sz - 1] : 0) + (((r - 1) & 1) == 1 ? 1 : 0);
            ++sz;
        } else {
            while (sz > 0 && bval[sz - 1] == b[r - 1]) --sz;
        }
        // ---- L(r)：上一个 d[j] < d[r] 的位置 +1 ----
        while (dt > 0 && d[dstack[dt - 1]] >= d[r]) --dt;
        int L = (dt > 0) ? dstack[dt - 1] + 1 : 0;
        dstack[dt++] = r;
        // ---- 查询：栈内位置 ≥ L 且奇偶与 r 相同的个数 ----
        if (sz > 0) {
            int lo = 0, hi = sz;
            while (lo < hi) { int mid = (lo + hi) >> 1; if (pos[mid] < L) lo = mid + 1; else hi = mid; }
            int idx = lo;
            if (idx < sz) {
                long long tot = (r & 1) ? c1[sz - 1] : c0[sz - 1];
                long long sub = idx ? ((r & 1) ? c1[idx - 1] : c0[idx - 1]) : 0;
                ans += tot - sub;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
