#include <bits/stdc++.h>
using namespace std;

static const int SHIFT = 22;

struct FastScanner {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int idx, len;

    FastScanner() : idx(0), len(0) {}

    inline char readChar() {
        if (idx >= len) {
            len = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (len <= 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool nextInt(T &out) {
        char c;
        do {
            c = readChar();
            if (!c) return false;
        } while (c != '-' && (c < '0' || c > '9'));

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }

        T num = 0;
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = readChar();
        }
        out = num * sign;
        return true;
    }
};

struct IdMap {
    vector<unsigned long long> keys;
    vector<int> vals;
    size_t mask;
    int cnt;

    explicit IdMap(size_t expected) : mask(0), cnt(0) {
        size_t size = 1;
        size_t need = expected * 2 + 16;
        while (size < need) size <<= 1;
        keys.assign(size, 0);
        vals.assign(size, 0);
        mask = size - 1;
    }

    inline unsigned long long mix(unsigned long long x) const {
        x ^= x >> 33;
        x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33;
        return x;
    }

    inline int getId(unsigned long long key) {
        size_t pos = (size_t)mix(key) & mask;
        while (true) {
            if (keys[pos] == 0) {
                keys[pos] = key;
                vals[pos] = ++cnt;
                return cnt;
            }
            if (keys[pos] == key) return vals[pos];
            pos = (pos + 1) & mask;
        }
    }
};

int main() {
    FastScanner fs;
    int n;
    if (!fs.nextInt(n)) return 0;

    vector<int> val(n + 1);
    for (int i = 1; i <= n; ++i) fs.nextInt(val[i]);

    vector<int> lc(n + 1, -1), rc(n + 1, -1);
    for (int i = 1; i <= n; ++i) {
        fs.nextInt(lc[i]);
        fs.nextInt(rc[i]);
    }

    // Get a parent-before-child order, then reverse it.
    vector<int> order;
    vector<int> st;
    order.reserve(n);
    st.reserve(n);
    st.push_back(1);

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);

        if (lc[u] != -1) st.push_back(lc[u]);
        if (rc[u] != -1) st.push_back(rc[u]);
    }

    vector<int> f(n + 1, 0), r(n + 1, 0), sz(n + 1, 0);
    IdMap ids((size_t)n * 2 + 5);
    int best = 0;

    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        int L = lc[u], R = rc[u];

        sz[u] = 1;
        if (L != -1) sz[u] += sz[L];
        if (R != -1) sz[u] += sz[R];

        int fL = (L == -1) ? 0 : f[L];
        int fR = (R == -1) ? 0 : f[R];
        int rL = (L == -1) ? 0 : r[L];
        int rR = (R == -1) ? 0 : r[R];

        // f[u]: canonical id of the subtree rooted at u.
        unsigned long long keyF =
            ((unsigned long long)(val[u] + 1) << (2 * SHIFT)) |
            ((unsigned long long)fL << SHIFT) |
            (unsigned long long)fR;

        // r[u]: canonical id of the mirrored version of that subtree.
        unsigned long long keyR =
            ((unsigned long long)(val[u] + 1) << (2 * SHIFT)) |
            ((unsigned long long)rR << SHIFT) |
            (unsigned long long)rL;

        f[u] = ids.getId(keyF);
        r[u] = ids.getId(keyR);

        // A subtree is symmetric iff it equals its mirror image.
        if (f[u] == r[u] && sz[u] > best) {
            best = sz[u];
        }
    }

    printf("%d\n", best);
    return 0;
}
