#include <bits/stdc++.h>
using namespace std;

/*
 * Problem: maintain a multiset with insert / erase-one / rank / kth /
 * predecessor / successor. Solved with a FHQ treap (split by key + merge).
 * n <= 1e5 and values fit in int, so static arrays are enough.
 */

static const int MAXN = 100005;

int lc[MAXN], rc[MAXN], val[MAXN], sz[MAXN];
unsigned int pri[MAXN];
int tot;
unsigned int seed;

unsigned int rnd() {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

int newNode(int x) {
    int p = ++tot;
    lc[p] = rc[p] = 0;
    val[p] = x;
    pri[p] = rnd();
    sz[p] = 1;
    return p;
}

void pushup(int p) {
    sz[p] = sz[lc[p]] + sz[rc[p]] + 1;
}

/* a gets all keys <= key, b gets all keys > key */
void split(int p, int key, int &a, int &b) {
    if (!p) {
        a = b = 0;
        return;
    }
    if (val[p] <= key) {
        a = p;
        split(rc[p], key, rc[p], b);
        pushup(a);
    } else {
        b = p;
        split(lc[p], key, a, lc[p]);
        pushup(b);
    }
}

int mergeNode(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (pri[a] < pri[b]) {
        rc[a] = mergeNode(rc[a], b);
        pushup(a);
        return a;
    } else {
        lc[b] = mergeNode(a, lc[b]);
        pushup(b);
        return b;
    }
}

/* k-th smallest value, 1-indexed; answer is guaranteed to exist */
int kth(int p, int k) {
    while (p) {
        int ls = sz[lc[p]];
        if (k <= ls) {
            p = lc[p];
        } else if (k == ls + 1) {
            return val[p];
        } else {
            k -= ls + 1;
            p = rc[p];
        }
    }
    return 0;
}

static char outbuf[1 << 16];
static int outlen = 0;

void writeInt(int x) {
    if (x < 0) {
        outbuf[outlen++] = '-';
        x = -x;
    }
    char tmp[16];
    int len = 0;
    do {
        tmp[len++] = char('0' + x % 10);
        x /= 10;
    } while (x);
    while (len) outbuf[outlen++] = tmp[--len];
    outbuf[outlen++] = '\n';
    if (outlen > (1 << 15)) {
        fwrite(outbuf, 1, outlen, stdout);
        outlen = 0;
    }
}

/* fast signed integer reader over a pre-read buffer */
int readInt(const char *buf, size_t len, size_t &pos) {
    while (pos < len && (buf[pos] < '0' || buf[pos] > '9') && buf[pos] != '-') ++pos;
    int sign = 1;
    if (pos < len && buf[pos] == '-') {
        sign = -1;
        ++pos;
    }
    int v = 0;
    while (pos < len && buf[pos] >= '0' && buf[pos] <= '9') {
        v = v * 10 + (buf[pos] - '0');
        ++pos;
    }
    return v * sign;
}

int main() {
    seed = 2463534242u;

    static char inbuf[1 << 20];
    size_t inlen = fread(inbuf, 1, sizeof(inbuf), stdin);
    size_t ip = 0;

    int n = readInt(inbuf, inlen, ip);
    int root = 0;

    for (int i = 0; i < n; ++i) {
        int opt = readInt(inbuf, inlen, ip);
        int x = readInt(inbuf, inlen, ip);

        if (opt == 1) {
            /* insert: split into (<= x-1) and (>= x), put the new node between */
            int a, b;
            split(root, x - 1, a, b);
            root = mergeNode(mergeNode(a, newNode(x)), b);
        } else if (opt == 2) {
            /* erase exactly one copy of x */
            int a, b, c, d;
            split(root, x - 1, a, b);
            split(b, x, c, d);
            if (c) {
                /* drop the root of c, keep its subtrees (keys < x and keys > x) */
                c = mergeNode(lc[c], rc[c]);
            }
            root = mergeNode(a, mergeNode(c, d));
        } else if (opt == 3) {
            /* number of elements strictly less than x, plus one */
            int a, b;
            split(root, x - 1, a, b);
            writeInt(sz[a] + 1);
            root = mergeNode(a, b);
        } else if (opt == 4) {
            writeInt(kth(root, x));
        } else if (opt == 5) {
            /* predecessor: largest value strictly less than x */
            int p = root, ans = 0;
            while (p) {
                if (val[p] < x) {
                    ans = val[p];
                    p = rc[p];
                } else {
                    p = lc[p];
                }
            }
            writeInt(ans);
        } else {
            /* successor: smallest value strictly greater than x */
            int p = root, ans = 0;
            while (p) {
                if (val[p] > x) {
                    ans = val[p];
                    p = lc[p];
                } else {
                    p = rc[p];
                }
            }
            writeInt(ans);
        }
    }

    if (outlen) fwrite(outbuf, 1, outlen, stdout);
    return 0;
}
