#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum;
    long long pre;
    long long suf;
    long long best;
};

static Node combine(const Node &a, const Node &b) {
    Node c;
    c.sum = a.sum + b.sum;
    c.pre = max(a.pre, a.sum + b.pre);
    c.suf = max(b.suf, b.sum + a.suf);
    c.best = max(max(a.best, b.best), a.suf + b.pre);
    return c;
}

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];

    FastScanner() : idx(0), size(0) {}

    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <typename T>
    bool nextInt(T &out) {
        char c = readChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = readChar();
            if (!c) return false;
        }

        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }

        T value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = readChar();
        }
        out = value * sign;
        return true;
    }
};

int main() {
    FastScanner fs;

    int n, m;
    if (!fs.nextInt(n)) return 0;
    fs.nextInt(m);

    int base = 1;
    while (base < n) base <<= 1;

    const long long NEG = -(1LL << 60);
    vector<Node> tree(base << 1);

    for (int i = 0; i < (base << 1); ++i) {
        tree[i].sum = 0;
        tree[i].pre = tree[i].suf = tree[i].best = NEG;
    }

    for (int i = 0; i < n; ++i) {
        long long v;
        fs.nextInt(v);
        tree[base + i] = Node{v, v, v, v};
    }

    for (int i = base - 1; i >= 1; --i) {
        tree[i] = combine(tree[i << 1], tree[(i << 1) | 1]);
    }

    while (m--) {
        int k;
        fs.nextInt(k);

        if (k == 1) {
            int a, b;
            fs.nextInt(a);
            fs.nextInt(b);
            --a;
            --b;
            if (a > b) swap(a, b);

            Node left{0, NEG, NEG, NEG};
            Node right{0, NEG, NEG, NEG};

            int l = a + base;
            int r = b + 1 + base;

            while (l < r) {
                if (l & 1) left = combine(left, tree[l++]);
                if (r & 1) right = combine(tree[--r], right);
                l >>= 1;
                r >>= 1;
            }

            Node ans = combine(left, right);
            printf("%lld\n", ans.best);
        } else {
            int p;
            long long s;
            fs.nextInt(p);
            fs.nextInt(s);
            --p;

            int idx = base + p;
            tree[idx] = Node{s, s, s, s};

            for (idx >>= 1; idx >= 1; idx >>= 1) {
                tree[idx] = combine(tree[idx << 1], tree[(idx << 1) | 1]);
            }
        }
    }

    return 0;
}
