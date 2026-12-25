#include <bits/stdc++.h>
using namespace std;
static const int IBUF = 1 << 20;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;
static inline char readChar() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, IBUF, stdin); ipos = 0; if (ilen <= 0) return 0; }
    return ibuf[ipos++];
}
static bool readInt(int &out) {
    char c;
    do { c = readChar(); if (!c) return false; } while (c != '-' && (c < '0' || c > '9'));
    int sign = 1;
    if (c == '-') { sign = -1; c = readChar(); }
    int val = 0;
    while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = readChar(); }
    out = val * sign;
    return true;
}
static const int OBUF = 1 << 20;
static char obuf[OBUF];
static int opos = 0;
static inline void flushOut() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void putChar(char c) { if (opos >= OBUF) flushOut(); obuf[opos++] = c; }
static inline void putInt(int x) {
    if (x == 0) { putChar('0'); return; }
    if (x < 0) { putChar('-'); x = -x; }
    char tmp[16]; int len = 0;
    while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
    if (opos + len > OBUF) flushOut();
    while (len > 0) obuf[opos++] = tmp[--len];
}
int main() {
    int n, m;
    if (!readInt(n) || !readInt(m)) return 0;
    vector<int> A((size_t)n * m);
    for (size_t k = 0, tot = (size_t)n * m; k < tot; k++) readInt(A[k]);
    int r, s;
    readInt(r); readInt(s);
    int cols = m - s + 1;
    vector<int> B((size_t)n * cols);
    vector<int> dq(m + 1);
    for (int i = 0; i < n; i++) {
        int head = 0, tail = 0;
        const int *row = &A[(size_t)i * m];
        int *brow = &B[(size_t)i * cols];
        for (int j = 0; j < m; j++) {
            int v = row[j];
            while (head < tail && row[dq[tail - 1]] <= v) tail--;
            dq[tail++] = j;
            if (dq[head] <= j - s) head++;
            if (j >= s - 1) brow[j - s + 1] = row[dq[head]];
        }
    }
    vector<int>().swap(A);
    int cap = n + 1;
    vector<int> qflat((size_t)cols * cap);
    vector<int> head(cols, 0), tail(cols, 0);
    for (int i = 0; i < n; i++) {
        size_t base = (size_t)i * cols;
        for (int j = 0; j < cols; j++) {
            int val = B[base + j];
            int *q = &qflat[(size_t)j * cap];
            int &hd = head[j]; int &tl = tail[j];
            while (tl > hd && B[(size_t)q[tl - 1] * cols + j] <= val) tl--;
            q[tl++] = i;
            if (q[hd] <= i - r) hd++;
        }
        if (i >= r - 1) {
            for (int j = 0; j < cols; j++) {
                if (j) putChar(' ');
                int rowidx = qflat[(size_t)j * cap + head[j]];
                putInt(B[(size_t)rowidx * cols + j]);
            }
            putChar('\n');
        }
    }
    flushOut();
    return 0;
}
