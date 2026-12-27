#include <bits/stdc++.h>
// LOTTERY - Tickets lottery
// C++14, fast IO, Fenwick Tree, coordinate compression

using namespace std;

// Fast IO
const int BUF_SIZE = 1 << 20;
char ibuf[BUF_SIZE], obuf[BUF_SIZE];
int ipos = 0, ilen = 0, opos = 0;

inline char getc_fast() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, BUF_SIZE, stdin);
        ipos = 0;
        if (!ilen) return EOF;
    }
    return ibuf[ipos++];
}

inline void putc_fast(char c) {
    if (opos == BUF_SIZE) {
        fwrite(obuf, 1, BUF_SIZE, stdout);
        opos = 0;
    }
    obuf[opos++] = c;
}

inline void flush_out() {
    fwrite(obuf, 1, opos, stdout);
    opos = 0;
}

inline int read_int() {
    int x = 0, f = 1;
    char c;
    do { c = getc_fast(); } while (c != '-' && (c < '0' || c > '9'));
    if (c == '-') f = -1, c = getc_fast();
    for (; c >= '0' && c <= '9'; c = getc_fast()) x = x * 10 + (c - '0');
    return x * f;
}

inline void write_int(int x) {
    if (x == 0) { putc_fast('0'); return; }
    if (x < 0) { putc_fast('-'); x = -x; }
    char buf[12];
    int len = 0;
    while (x) { buf[len++] = x % 10 + '0'; x /= 10; }
    for (int i = len - 1; i >= 0; --i) putc_fast(buf[i]);
}

// Fenwick Tree (1-based)
struct Fenwick {
    vector<int> bit;
    int n;
    Fenwick(int sz) : n(sz), bit(sz + 2, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) bit[i] += v;
    }
    int sum(int i) const {
        int r = 0;
        for (; i > 0; i -= i & -i) r += bit[i];
        return r;
    }
    // Find smallest idx s.t. sum(idx) >= k
    int kth(int k) const {
        int idx = 0, mask = 1 << 20;
        for (; mask; mask >>= 1) {
            int t = idx + mask;
            if (t <= n && bit[t] < k) {
                idx = t;
                k -= bit[t];
            }
        }
        return idx + 1;
    }
};

int main() {
    int T = read_int();
    while (T--) {
        int c = read_int(), k = read_int();
        vector<int> ops(c), vals;
        for (int i = 0; i < c; ++i) {
            int x = read_int();
            ops[i] = x;
            if (x != 0) vals.push_back(x);
        }
        // Coordinate compression
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int m = vals.size();
        unordered_map<int, int> val2idx;
        for (int i = 0; i < m; ++i) val2idx[vals[i]] = i + 1; // 1-based
        Fenwick bit(m);
        int total = 0;
        for (int i = 0; i < c; ++i) {
            int x = ops[i];
            if (x == 0) {
                if (total < k) {
                    putc_fast('-'); putc_fast('1'); putc_fast('\n');
                } else {
                    int idx = bit.kth(k);
                    write_int(vals[idx - 1]);
                    putc_fast('\n');
                }
            } else {
                int idx = val2idx[x];
                bit.add(idx, 1);
                ++total;
            }
        }
    }
    flush_out();
    return 0;
}
