// LOJ 503 「LibreOJ β Round」ZQC 的课堂
// 记 P[0]=1, P[i]=1+Σ_{j<=i} v_j（x、y 各一套）。第 i 条线段穿轴 <=> P[i-1] 与 P[i] 异号。
// 于是答案 = (x 前缀数组相邻异号数) + (y 前缀数组相邻异号数)。
// 修改 v_pos 即对前缀数组 [pos..n] 区间加偶数 delta，需维护"相邻异号数"。
// 分块：每块存 base[]、整块 lazy；块内相邻对 i 的异号条件等价于 lazy ∈ (lo,hi)，
// lo=-max(base_i,base_{i+1}), hi=-min(...)。把 2B 个事件 (lo,+1)/(hi,-1) 排序做前缀和，
// 块内异号数 = Σ_{ev<L} delta，一次 lower_bound。块间相邻对单独 O(1) 维护。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;

struct Tracker {
    int n;                              // 前缀数组长 n+1，相邻对 n 个
    int B, nb;
    vector<int> base, lazy;
    vector<vector<int>> evs, pref;      // 每块事件值 + 事件前缀和
    vector<int> cnt, bcnt;
    long long total;

    int blockEnd(int b) const { return min(n, (b + 1) * B - 1); }

    int countAt(int b, int L) const {
        const vector<int> &v = evs[b];
        int idx = (int)(lower_bound(v.begin(), v.end(), L) - v.begin());
        return pref[b][idx];
    }

    void rebuild(int b) {
        int l = b * B, r = blockEnd(b);
        vector<pair<int, int>> e;
        e.reserve(2 * max(0, r - l));
        for (int i = l; i < r; i++) {
            int lo = -max(base[i], base[i + 1]);
            int hi = -min(base[i], base[i + 1]);
            e.push_back({lo, 1});
            e.push_back({hi, -1});
        }
        sort(e.begin(), e.end());
        evs[b].resize(e.size());
        pref[b].resize(e.size() + 1);
        for (size_t k = 0; k < e.size(); k++) evs[b][k] = e[k].first;
        pref[b][0] = 0;
        for (size_t k = 0; k < e.size(); k++) pref[b][k + 1] = pref[b][k] + e[k].second;
        cnt[b] = countAt(b, lazy[b]);
    }

    int valueAt(int p) const { return base[p] + lazy[p / B]; }

    int boundaryOf(int b) const {
        int v1 = base[blockEnd(b)] + lazy[b];
        int v2 = base[(b + 1) * B] + lazy[b + 1];
        return ((v1 < 0) != (v2 < 0)) ? 1 : 0;
    }

    void build(const vector<int>& a) {
        n = (int)a.size() - 1;
        B = 150;
        nb = (n + 1 + B - 1) / B;
        base = a;
        lazy.assign(nb, 0);
        evs.assign(nb, {});
        pref.assign(nb, {});
        cnt.assign(nb, 0);
        bcnt.assign(max(0, nb - 1), 0);
        for (int b = 0; b < nb; b++) rebuild(b);
        total = 0;
        for (int b = 0; b < nb; b++) total += cnt[b];
        for (int b = 0; b + 1 < nb; b++) {
            bcnt[b] = boundaryOf(b);
            total += bcnt[b];
        }
    }

    void update(int pos, int delta) {
        if (delta == 0) return;
        int b0 = pos / B;
        int l = b0 * B, r = blockEnd(b0);
        total -= cnt[b0];
        for (int i = l; i <= r; i++) base[i] += lazy[b0];
        lazy[b0] = 0;
        for (int i = max(pos, l); i <= r; i++) base[i] += delta;
        rebuild(b0);
        total += cnt[b0];
        for (int b = b0 + 1; b < nb; b++) {
            total -= cnt[b];
            lazy[b] += delta;
            cnt[b] = countAt(b, lazy[b]);
            total += cnt[b];
        }
        for (int b = max(0, b0 - 1); b + 1 < nb; b++) {
            total -= bcnt[b];
            bcnt[b] = boundaryOf(b);
            total += bcnt[b];
        }
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> ax(n + 1), ay(n + 1);
    ax[0] = ay[0] = 1;
    for (int i = 1; i <= n; i++) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        ax[i] = ax[i - 1] + x;
        ay[i] = ay[i - 1] + y;
    }
    Tracker tx, ty;
    tx.build(ax);
    ty.build(ay);

    int q;
    if (scanf("%d", &q) != 1) return 0;
    int pos = 1;
    for (int t = 0; t < q; t++) {
        char op[4];
        if (scanf(" %3s", op) != 1) break;
        if (op[0] == 'B') {
            if (pos > 1) pos--;
        } else if (op[0] == 'F') {
            if (pos < n) pos++;
        } else if (op[0] == 'C') {
            int nx, ny;
            scanf("%d %d", &nx, &ny);
            int dx = nx - (tx.valueAt(pos) - tx.valueAt(pos - 1));
            int dy = ny - (ty.valueAt(pos) - ty.valueAt(pos - 1));
            tx.update(pos, dx);
            ty.update(pos, dy);
        } else {                       // 'Q'
            printf("%lld\n", tx.total + ty.total);
        }
    }
    return 0;
}
