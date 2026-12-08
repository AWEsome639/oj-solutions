// P1695 Measuring Traffic（精确解 + 紧范围）
// 设 m0 = 第 1 英里之前的主路流量；沿路 on 段 +[a,b]、off 段 −[a,b]、none 段须落在 [a,b]。
// 对固定 m0 做区间传播即可判断可行并得到 mN 区间。
// m0 的枚举范围由 none 约束直接给出：
//   前缀匝道和 S_i ∈ [A_i,B_i]（A_i 取每段下界、B_i 取上界）
//   约束 lo_i ≤ m0+S_i ≤ hi_i ⇒ m0 ∈ [lo_i−B_i, hi_i−A_i]
//   ⇒ m0 ∈ [ max_i(lo_i−B_i), min_i(hi_i−A_i) ]
#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;
static char s[105][8];
static int tp[105];          // 1=on 2=off 0=none
static int lo[105], hi[105];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%s %d %d", s[i], &lo[i], &hi[i]);
        tp[i] = (strcmp(s[i], "on") == 0) ? 1 : (strcmp(s[i], "off") == 0 ? 2 : 0);
    }
    long long Lo0 = -(1LL << 60), Hi0 = (1LL << 60);
    long long A = 0, B = 0;
    for (int i = 1; i <= n; ++i) {
        if (tp[i] == 0) {
            Lo0 = max(Lo0, (long long)lo[i] - B);
            Hi0 = min(Hi0, (long long)hi[i] - A);
        } else if (tp[i] == 1) { A += lo[i]; B += hi[i]; }
        else { A -= hi[i]; B -= lo[i]; }
    }
    if (Lo0 > Hi0) { printf("0 0\n0 0\n"); return 0; }
    bool any = false;
    long long bLo = 0, bHi = 0, aLo = 0, aHi = 0;
    if (Lo0 < 0) Lo0 = 0;                       // 车流量不可能为负
    for (long long m0 = Lo0; m0 <= Hi0; ++m0) {
        long long l = m0, h = m0;
        bool ok = true;
        for (int i = 1; i <= n; ++i) {
            if (tp[i] == 1) { l += lo[i]; h += hi[i]; }
            else if (tp[i] == 2) { l -= hi[i]; h -= lo[i]; }
            else { l = max(l, (long long)lo[i]); h = min(h, (long long)hi[i]); }
            if (l < 0) l = 0;                       // 区间下界不得为负
            if (l > h) { ok = false; break; }
        }
        if (!ok) continue;
        if (!any) { bLo = bHi = m0; aLo = l; aHi = h; any = true; }
        else {
            bLo = min(bLo, m0); bHi = max(bHi, m0);
            aLo = min(aLo, l);  aHi = max(aHi, h);
        }
    }
    printf("%lld %lld\n%lld %lld\n", bLo, bHi, aLo, aHi);
    return 0;
}
