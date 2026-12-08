// LOJ #3751 「SDOI2009」HH 的项链  (displayId 3751 / real id 41867)
// 离线 + 树状数组：按右端点升序处理询问，每个数值只在“最后一次出现的位置”记 1，
// 则 [l, r] 内不同数值个数 = sum(r) - sum(l - 1)。O((n + m) log n)。
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace io {

const int IN_BUF = 1 << 16;

char ibuf[IN_BUF];
int ipos = 0, ilen = 0;

inline int gc() {
    if (ipos == ilen) {
        ilen = static_cast<int>(fread(ibuf, 1, IN_BUF, stdin));
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return static_cast<unsigned char>(ibuf[ipos++]);
}

inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    out = v;
    return true;
}

const int OUT_BUF = 1 << 16;

char obuf[OUT_BUF];
int olen = 0;

inline void flushOut() {
    if (olen > 0) {
        fwrite(obuf, 1, static_cast<size_t>(olen), stdout);
        olen = 0;
    }
}

inline void putChar(char c) {
    if (olen == OUT_BUF) flushOut();
    obuf[olen++] = c;
}

// 只写数字本身，行间分隔由调用方补 '\n'（末行不带换行，与样例逐字节一致；
// 本题 checker 为 integers，按 token 比较，行尾空白不影响判定）。
void writeInt(int v) {
    char tmp[16];
    int k = 0;
    if (v == 0) tmp[k++] = '0';
    while (v > 0) {
        tmp[k++] = static_cast<char>('0' + v % 10);
        v /= 10;
    }
    while (k > 0) putChar(tmp[--k]);
}

}  // namespace io

struct Fenwick {
    int n;
    std::vector<int> t;

    explicit Fenwick(int n_) : n(n_), t(static_cast<size_t>(n_) + 1, 0) {}

    void add(int pos, int delta) {
        for (; pos <= n; pos += pos & (-pos)) t[static_cast<size_t>(pos)] += delta;
    }

    int sum(int pos) const {
        int s = 0;
        for (; pos > 0; pos -= pos & (-pos)) s += t[static_cast<size_t>(pos)];
        return s;
    }
};

struct Query {
    int l, r, id;
};

static const int MAX_VALUE = 1000000;

int lastPos[MAX_VALUE + 2];

int main() {
    int n = 0;
    if (!io::readInt(n)) {
        io::flushOut();
        return 0;
    }

    std::vector<int> a(static_cast<size_t>(n) + 1, 0);
    for (int i = 1; i <= n; ++i) io::readInt(a[static_cast<size_t>(i)]);

    int m = 0;
    io::readInt(m);
    if (m < 0) m = 0;

    std::vector<Query> qs(static_cast<size_t>(m));
    for (int i = 0; i < m; ++i) {
        io::readInt(qs[static_cast<size_t>(i)].l);
        io::readInt(qs[static_cast<size_t>(i)].r);
        qs[static_cast<size_t>(i)].id = i;
    }

    std::sort(qs.begin(), qs.end(), [](const Query &x, const Query &y) {
        if (x.r != y.r) return x.r < y.r;
        return x.id < y.id;
    });

    Fenwick fw(n);
    std::vector<int> ans(static_cast<size_t>(m), 0);

    int cur = 0;
    for (int i = 0; i < m; ++i) {
        const Query &q = qs[static_cast<size_t>(i)];
        while (cur < q.r) {
            ++cur;
            int v = a[static_cast<size_t>(cur)];
            int &p = lastPos[v];
            if (p != 0) fw.add(p, -1);
            fw.add(cur, 1);
            p = cur;
        }
        ans[static_cast<size_t>(q.id)] = fw.sum(q.r) - fw.sum(q.l - 1);
    }

    for (int i = 0; i < m; ++i) {
        if (i > 0) io::putChar('\n');
        io::writeInt(ans[static_cast<size_t>(i)]);
    }
    io::flushOut();
    return 0;
}
