#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

namespace FastIO {
    static const int S = 1 << 22;
    char ibuf[S], obuf[S];
    int ipos = 0, ilen = 0, opos = 0;
    inline char gc() {
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, S, stdin);
            ipos = 0;
            if (ilen == 0) return EOF;
        }
        return ibuf[ipos++];
    }
    template <typename T>
    inline bool read(T &x) {
        char c; T sign = 1; x = 0;
        c = gc();
        if (c == EOF) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = gc();
            if (c == EOF) return false;
        }
        if (c == '-') { sign = -1; c = gc(); }
        while (c >= '0' && c <= '9') { x = x * 10 + (T)(c - '0'); c = gc(); }
        x *= sign;
        return true;
    }
    inline void pc(char c) {
        if (opos == S) { fwrite(obuf, 1, opos, stdout); opos = 0; }
        obuf[opos++] = c;
    }
    template <typename T>
    inline void write(T x) {
        if (x == 0) { pc('0'); return; }
        if (x < 0) { pc('-'); x = -x; }
        char s[30]; int cnt = 0;
        while (x > 0) { s[cnt++] = char('0' + (int)(x % 10)); x /= 10; }
        while (cnt--) pc(s[cnt]);
    }
    template <typename T>
    inline void writeln(T x) { write(x); pc('\n'); }
    inline void flush() { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

/* ---- 题意 ----
 * 长度为 m 的序列 a，同时把所有严格局部极小 i 置为 max(a[i-1], a[i+1])，
 * 迭代到稳定，求稳定序列的元素和（10^99 天 >= 稳定所需轮数）。
 *
 * 观测一：某格一旦"上升"，就变成左右邻居的较大值，即与其中一侧相等，
 *         且值单调不减 => 该侧邻居日后永不高于它 => 该格此后永久冻结。
 *         故每格至多上升一次。
 * 观测二：同一轮的上升格互不相邻（否则一边要求 a[i+1]>a[i]、
 *         另一边要求 a[i]>a[i+1]，矛盾），所以同轮内顺序处理不会互相污染。
 * 观测三：格 i 上升的充要条件是"存在某一时刻左右邻居都严格大于 a[i]"，
 *         且它取"最早满足时刻"的 max(邻居值)；此刻两个邻居的值已固定
 *         （若邻居将来还能升，需 a[i] 先超过它，而 i 一旦上升到
 *          max(邻居) >= 该邻居，便再也不会超过它）。
 * 结论：按"轮"BFS，用队列把受影响位置逐层推进，每格只处理一次，O(m)。
 */
int main() {
    int n, q;
    if (!FastIO::read(n)) return 0;
    FastIO::read(q);

    static int b[1000005];
    for (int i = 0; i < n; ++i) FastIO::read(b[i]);

    static int vals[1000005];
    static int markArr[1000005];
    static int stamp = 0;

    for (int qi = 0; qi < q; ++qi) {
        int l, r;
        FastIO::read(l); FastIO::read(r);
        --l; --r;                       /* 0-indexed, inclusive */
        int m = r - l + 1;

        if (m <= 2) {                   /* 无内部格，永不变 */
            long long s = 0;
            for (int i = l; i <= r; ++i) s += b[i];
            FastIO::writeln(s);
            continue;
        }

        for (int i = 0; i < m; ++i) vals[i] = b[l + i];

        vector<int> cur, nxt;
        cur.reserve(m / 2 + 2);
        nxt.reserve(m / 2 + 2);

        ++stamp;
        for (int i = 1; i + 1 < m; ++i) {
            if (vals[i - 1] > vals[i] && vals[i + 1] > vals[i]) {
                cur.push_back(i);
                markArr[i] = stamp;
            }
        }

        while (!cur.empty()) {
            for (size_t k = 0; k < cur.size(); ++k) {
                int i = cur[k];
                int v = vals[i - 1] > vals[i + 1] ? vals[i - 1] : vals[i + 1];
                vals[i] = v;            /* 上升一次，永久冻结 */
            }
            ++stamp;
            nxt.clear();
            for (size_t k = 0; k < cur.size(); ++k) {
                int i = cur[k];
                for (int d = -1; d <= 1; d += 2) {
                    int j = i + d;
                    if (j < 1 || j + 1 >= m) continue;
                    if (markArr[j] == stamp) continue;
                    if (vals[j - 1] > vals[j] && vals[j + 1] > vals[j]) {
                        markArr[j] = stamp;
                        nxt.push_back(j);
                    }
                }
            }
            cur.swap(nxt);
        }

        long long s = 0;
        for (int i = 0; i < m; ++i) s += vals[i];
        FastIO::writeln(s);
    }

    FastIO::flush();
    return 0;
}
