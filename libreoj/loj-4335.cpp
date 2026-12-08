// LOJ 4335 「CSP-S 2024」超速检测
// 每辆车在主干道上超速的区间为 [l, r) 或 [l, r]（端点用分数精确表示）：
//   a=0 : v>V 时整段 [d, L]
//   a>0 : v>V 时 [d, L]；否则 (d + (V^2-v^2)/(2a), L]，且需 L 处仍超速
//   a<0 : v>V 时 [d, min(L, d+(v^2-V^2)/(2|a|)))，若越过 L 则 [d, L]
// 第一问：每个区间内是否有测速仪（有序数组二分）。
// 第二问：最少保留多少测速仪能命中所有「被判定超速」的区间 = 区间选点贪心
//         （按右端点升序，若上一个保留点不在区间内，则保留右端点内最靠右的测速仪）。
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;

struct Iv { ll lNum, lDen, rNum, rDen; bool lInc, rInc; };

static bool cmpR(const Iv &a, const Iv &b) {
    return (__int128)a.rNum * b.rDen < (__int128)b.rNum * a.rDen;
}

int main() {
    if (FILE *f = fopen("detect.in", "r")) {  // LOJ 文件 IO 题
        fclose(f);
        freopen("detect.in", "r", stdin);
        freopen("detect.out", "w", stdout);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m; ll L, V;
        scanf("%d %d %lld %lld", &n, &m, &L, &V);
        vector<ll> d(n), v(n), a(n);
        for (int i = 0; i < n; i++) scanf("%lld %lld %lld", &d[i], &v[i], &a[i]);
        vector<ll> p(m);
        for (int j = 0; j < m; j++) scanf("%lld", &p[j]);
        ll VV = V * V;
        vector<Iv> det;
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            ll dd = d[i], vv = v[i], aa = a[i];
            bool ok = false;
            Iv iv{};
            if (aa == 0) {
                if (vv > V) { ok = true; iv = {dd, 1, L, 1, true, true}; }
            } else if (aa > 0) {
                ll sL = vv * vv + 2 * aa * (L - dd);  // L 处速度平方
                if (sL > VV) {
                    ok = true;
                    iv.rNum = L; iv.rDen = 1; iv.rInc = true;
                    if (vv > V) { iv.lNum = dd; iv.lDen = 1; iv.lInc = true; }
                    else {
                        ll den = 2 * aa;
                        iv.lNum = dd * den + (VV - vv * vv);
                        iv.lDen = den;
                        iv.lInc = false;  // 恰好等于 V 的位置不算超速
                    }
                }
            } else {
                if (vv > V) {
                    ok = true;
                    ll den = -2 * aa;
                    ll num = vv * vv - VV;          // r = dd + num/den
                    ll c = num - (L - dd) * den;    // sign(r - L)
                    iv.lNum = dd; iv.lDen = 1; iv.lInc = true;
                    if (c > 0) { iv.rNum = L; iv.rDen = 1; iv.rInc = true; }
                    else { iv.rNum = dd * den + num; iv.rDen = den; iv.rInc = false; }
                }
            }
            if (!ok) continue;
            // 第一个满足下界的测速仪
            int lo = 0, hi = m;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                bool sat = iv.lInc ? (p[mid] * iv.lDen >= iv.lNum)
                                   : (p[mid] * iv.lDen > iv.lNum);
                if (sat) hi = mid; else lo = mid + 1;
            }
            if (lo == m) continue;
            bool sat = iv.rInc ? (p[lo] * iv.rDen <= iv.rNum)
                               : (p[lo] * iv.rDen < iv.rNum);
            if (!sat) continue;
            cnt++;
            det.push_back(iv);
        }
        // 第二问贪心
        sort(det.begin(), det.end(), cmpR);
        int kept = 0;
        ll last = -1;
        for (const Iv &iv : det) {
            if (kept > 0) {
                bool cov = iv.lInc ? (last * iv.lDen >= iv.lNum)
                                   : (last * iv.lDen > iv.lNum);
                if (cov) continue;
            }
            // 取右端点内最靠右的测速仪
            int lo = 0, hi = m;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                bool sat = iv.rInc ? (p[mid] * iv.rDen <= iv.rNum)
                                   : (p[mid] * iv.rDen < iv.rNum);
                if (sat) lo = mid + 1; else hi = mid;
            }
            int idx = lo - 1;
            last = p[idx];
            kept++;
        }
        printf("%d %d\n", cnt, m - kept);
    }
    return 0;
}
