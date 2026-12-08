// UOJ #515 【UR #19】前进四
// 单点修改 a_x=v；查询 a_x..a_n 的「不同后缀最小值个数」= a[x..n] 中严格后缀最小值的个数
// （即从右往左扫的严格下降记录数）。线段树维护 (区间最小值 mn, 记录数 cnt, 左半贡献 lcont)。
#include <cstdio>
#include <algorithm>

namespace {

const int INF = 2000000000;
const int MAXSZ = 1 << 20;

int sz;
int mn[2 * MAXSZ + 2];      // 区间最小值
int cnt[2 * MAXSZ + 2];     // 区间内严格后缀最小值个数（入射 = +inf）
int lcont[2 * MAXSZ + 2];   // 左孩子在本区间内的贡献 = 左孩子按入射 mn[右孩子] 计数的记录数

// 子树 node 内、入射运行最小值为 v 时的记录数
inline int count_less(int node, int v) {
    if (mn[node] >= v) return 0;
    int res = 0;
    while (node < sz) {
        int r = (node << 1) | 1;
        if (mn[r] >= v) {          // 右半无贡献，入射不变，只进左半
            node = r ^ 1;
        } else {                   // 右半有记录：右半递归 + 左半按 mn[右] 的整块贡献
            res += lcont[node];
            node = r;
        }
    }
    return res + 1;
}

char ibuf[1 << 22];
int ipos = 0, ilen = 0;

inline int gc() {
    if (ipos == ilen) {
        ilen = static_cast<int>(fread(ibuf, 1, sizeof(ibuf), stdin));
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

inline int read_int() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

char obuf[1 << 23];
int opos = 0;

inline void write_int(int x) {
    char tmp[12];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    while (x > 0) { tmp[len++] = static_cast<char>('0' + x % 10); x /= 10; }
    while (len > 0) obuf[opos++] = tmp[--len];
    obuf[opos++] = '\n';
}

}  // namespace

int main() {
    int n = read_int();
    int q = read_int();
    sz = 1;
    while (sz < n) sz <<= 1;
    for (int i = 0; i < sz; i++) {
        int p = sz + i;
        if (i < n) { mn[p] = read_int(); cnt[p] = 1; }
        else { mn[p] = INF; cnt[p] = 0; }
        lcont[p] = 0;
    }
    for (int p = sz - 1; p >= 1; p--) {
        int L = p << 1, R = L | 1;
        int ml = mn[L], mr = mn[R];
        mn[p] = ml < mr ? ml : mr;
        int c = count_less(L, mr);
        lcont[p] = c;
        cnt[p] = cnt[R] + c;
    }

    int lp[24], rp[24];
    for (int t = 0; t < q; t++) {
        int op = read_int();
        if (op == 1) {
            int x = read_int();
            int v = read_int();
            int p = sz + (x - 1);
            mn[p] = v;
            cnt[p] = 1;
            p >>= 1;
            while (p >= 1) {
                int L = p << 1, R = L | 1;
                int ml = mn[L], mr = mn[R];
                mn[p] = ml < mr ? ml : mr;
                int c = count_less(L, mr);
                lcont[p] = c;
                cnt[p] = cnt[R] + c;
                p >>= 1;
            }
        } else {
            int x = read_int();
            int a = sz + (x - 1);
            int b = sz + n;
            int nl = 0, nr = 0;
            while (a < b) {
                if (a & 1) lp[nl++] = a++;
                if (b & 1) { --b; rp[nr++] = b; }
                a >>= 1;
                b >>= 1;
            }
            int cur = INF, ans = 0;
            for (int k = 0; k < nr + nl; k++) {
                int nd = (k < nr) ? rp[k] : lp[nl - 1 - (k - nr)];
                if (mn[nd] >= cur) continue;
                ans += (cur == INF) ? cnt[nd] : count_less(nd, cur);
                cur = mn[nd];
            }
            write_int(ans);
        }
    }
    fwrite(obuf, 1, static_cast<size_t>(opos), stdout);
    return 0;
}
