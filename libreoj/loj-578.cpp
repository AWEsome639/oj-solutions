// LOJ 578 「LibreOJ NOI Round #2」小球进洞
// 两条路径：
//  1) 没有修改操作：一次性贪心求出 b（按 (a,i) 升序，取 <=a 的最大空闲整点），
//     离线把询问按 l 排序，BIT 维护 b<=l 的小球的 a 分布，O((n+q)logn) 回答 a>=r 的 (a+b) 和。
//  2) 有修改操作：每次修改后 O(n log n) 重建 b、O(n) 回答（只够小数据）。
#include <cstdio>
#include <vector>
#include <map>
#include <algorithm>
#include <cstring>

using namespace std;
typedef long long ll;

int n, q;
vector<ll> a, b;
int maxv = 0;

void rebuild() {
    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [](int x, int y) {
        if (a[x] != a[y]) return a[x] < a[y];
        return x < y;
    });
    ll mn = a[0], mx = a[0];
    for (int i = 1; i < n; i++) { mn = min(mn, a[i]); mx = max(mx, a[i]); }
    map<ll, ll> freeInt;   // lo -> hi
    freeInt[mn - n - 2] = mx + 1;
    for (int k = 0; k < n; k++) {
        int idx = ord[k];
        ll A = a[idx];
        auto it = freeInt.upper_bound(A);
        --it;
        ll lo = it->first, hi = it->second;
        ll p = min(A, hi);
        freeInt.erase(it);
        if (lo <= p - 1) freeInt[lo] = p - 1;
        if (p + 1 <= hi) freeInt[p + 1] = hi;
        b[idx] = p;
    }
}

// ---------- BIT ----------
vector<ll> bitA, bitB;
inline void add(vector<ll> &t, int i, ll v) {
    for (; i <= maxv + 2; i += i & -i) t[i] += v;
}
inline ll qry(const vector<ll> &t, int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    a.assign(n, 0); b.assign(n, 0);
    for (int i = 0; i < n; i++) { scanf("%lld", &a[i]); }
    struct Op { int t; ll x, y; };
    vector<Op> ops(q);
    bool hasUpdate = false;
    for (int i = 0; i < q; i++) {
        int t; ll x, y;
        scanf("%d %lld %lld", &t, &x, &y);
        ops[i] = {t, x, y};
        if (t == 1) hasUpdate = true;
    }
    if (!hasUpdate) {
        // 静态：一次重建
        rebuild();
        maxv = 2 * n + 2;
        for (int i = 0; i < n; i++) maxv = max((ll)maxv, a[i]);
        // 小球按 b 升序
        vector<int> ord(n);
        for (int i = 0; i < n; i++) ord[i] = i;
        sort(ord.begin(), ord.end(), [](int x, int y) { return b[x] < b[y]; });
        // 询问按 l 升序
        vector<int> qs;
        for (int i = 0; i < q; i++) if (ops[i].t == 2) qs.push_back(i);
        sort(qs.begin(), qs.end(), [&](int x, int y) { return ops[x].x < ops[y].x; });
        bitA.assign(maxv + 3, 0); bitB.assign(maxv + 3, 0);
        vector<ll> ans(q, 0);
        int ptr = 0;
        ll totA = 0, totB = 0;
        for (int qi : qs) {
            ll l = ops[qi].x, r = ops[qi].y;
            while (ptr < n && b[ord[ptr]] <= l) {
                int idx = ord[ptr++];
                int pos = (int)a[idx];
                if (pos > maxv) pos = maxv;
                add(bitA, pos, a[idx]);
                add(bitB, pos, b[idx]);
                totA += a[idx]; totB += b[idx];
            }
            int lim = (int)min((ll)maxv, r - 1);
            ll sa = totA - qry(bitA, lim);
            ll sb = totB - qry(bitB, lim);
            ans[qi] = sa + sb;
        }
        for (int i = 0; i < q; i++) if (ops[i].t == 2) printf("%lld\n", ans[i]);
        return 0;
    }
    // 动态：逐次模拟
    bool valid = false;
    for (int t = 0; t < q; t++) {
        if (ops[t].t == 1) {
            a[(int)ops[t].x - 1] = ops[t].y;
            valid = false;
        } else {
            if (!valid) { rebuild(); valid = true; }
            ll l = ops[t].x, r = ops[t].y;
            ll ans = 0;
            for (int i = 0; i < n; i++)
                if (b[i] <= l && a[i] >= r) ans += a[i] + b[i];
            printf("%lld\n", ans);
        }
    }
    return 0;
}
