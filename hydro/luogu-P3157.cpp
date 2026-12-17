#include <bits/stdc++.h>
using namespace std;

// Fast input reader.
struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];

    FastScanner() : idx(0), size(0) {}

    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool nextInt(T &out) {
        char c = getChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }
        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }
        T num = 0;
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = getChar();
        }
        out = num * sign;
        return true;
    }
};

// One-dimensional Fenwick tree.
struct Fenwick {
    int n;
    vector<int> tree;

    Fenwick(int n = 0) : n(n), tree(n + 1, 0) {}

    inline void add(int i, int delta) {
        for (; i <= n; i += i & -i) tree[i] += delta;
    }

    inline int sum(int i) const {
        int res = 0;
        for (; i > 0; i -= i & -i) res += tree[i];
        return res;
    }
};

// Two-dimensional Fenwick tree over positions and values.
struct Fenwick2D {
    int n;
    vector<vector<int> > ys;
    vector<vector<int> > tree;

    Fenwick2D(int n = 0) : n(n) {}

    void build(const vector<int> &a) {
        ys.assign(n + 1, vector<int>());
        for (int i = 1; i <= n; ++i) {
            for (int j = i; j <= n; j += j & -j) {
                ys[j].push_back(a[i]);
            }
        }

        tree.assign(n + 1, vector<int>());
        for (int i = 1; i <= n; ++i) {
            sort(ys[i].begin(), ys[i].end());
            tree[i].assign(ys[i].size() + 1, 0);
        }
    }

    inline void add(int p, int v) {
        for (int i = p; i <= n; i += i & -i) {
            int idx = int(lower_bound(ys[i].begin(), ys[i].end(), v) - ys[i].begin()) + 1;
            for (int j = idx; j < (int)tree[i].size(); j += j & -j) {
                ++tree[i][j];
            }
        }
    }

    // Count inserted points with position <= p and value <= v.
    inline int sum(int p, int v) const {
        if (p <= 0 || v <= 0) return 0;
        if (p > n) p = n;
        if (v > n) v = n;

        int res = 0;
        for (int i = p; i > 0; i -= i & -i) {
            int idx = int(upper_bound(ys[i].begin(), ys[i].end(), v) - ys[i].begin());
            for (int j = idx; j > 0; j -= j & -j) {
                res += tree[i][j];
            }
        }
        return res;
    }
};

int main() {
    FastScanner fs;

    int n, m;
    if (!fs.nextInt(n)) return 0;
    fs.nextInt(m);

    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) fs.nextInt(a[i]);

    vector<int> del(m + 1);
    vector<int> when(n + 1, m + 1);
    for (int i = 1; i <= m; ++i) {
        fs.nextInt(del[i]);
        when[del[i]] = i;
    }

    vector<int> pos(n + 1);
    for (int i = 1; i <= n; ++i) pos[a[i]] = i;

    Fenwick posBIT(n), valBIT(n);
    Fenwick2D fw(n);
    fw.build(a);

    long long inv = 0;

    // Insert one point and add all new inversion pairs involving it.
    auto insertPoint = [&](int p, int v) {
        int leftPos = posBIT.sum(p - 1);
        int smallerVal = valBIT.sum(v - 1);
        int lessLeft = fw.sum(p - 1, v - 1);

        inv += (long long)leftPos + smallerVal - 2LL * lessLeft;

        posBIT.add(p, 1);
        valBIT.add(v, 1);
        fw.add(p, v);
    };

    // Start from the final set: elements that are never deleted.
    for (int i = 1; i <= n; ++i) {
        int v = a[i];
        if (when[v] == m + 1) {
            insertPoint(i, v);
        }
    }

    vector<long long> ans(m + 1);

    // Insert deleted elements in reverse order.
    for (int t = m; t >= 1; --t) {
        int v = del[t];
        insertPoint(pos[v], v);
        ans[t] = inv;
    }

    for (int t = 1; t <= m; ++t) {
        printf("%lld\n", ans[t]);
    }

    return 0;
}
