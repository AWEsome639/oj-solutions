#include <bits/stdc++.h>
using namespace std;

static const int ROWS = 50;
static const int COLS = 100000;
static const int W = COLS + 1; // successor row width, with sentinel at COLS

static int nxtArr[ROWS * W];
static vector<int> parent;
static vector<int> dsuSize;

static inline int findNext(int a) {
    int r = a;
    while (nxtArr[r] != r) r = nxtArr[r];
    while (nxtArr[a] != r) {
        int t = nxtArr[a];
        nxtArr[a] = r;
        a = t;
    }
    return r;
}

static inline int findp(int a) {
    while (parent[a] != a) {
        parent[a] = parent[parent[a]];
        a = parent[a];
    }
    return a;
}

static inline void unite(int a, int b) {
    a = findp(a); b = findp(b);
    if (a == b) return;
    if (dsuSize[a] > dsuSize[b]) { int t = a; a = b; b = t; }
    parent[a] = b;
    dsuSize[b] += dsuSize[a];
}

static char inbuf[1 << 20];
static int inpos = 0, inlen = 0;
static inline int readInt() {
    int c;
    for (;;) {
        if (inpos >= inlen) { inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen <= 0) return -1; }
        c = (unsigned char)inbuf[inpos++];
        if (c > ' ') break;
    }
    int x = 0;
    while (c > ' ') {
        x = x * 10 + (c - '0');
        if (inpos >= inlen) { inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen <= 0) break; }
        c = (unsigned char)inbuf[inpos++];
    }
    return x;
}

int main() {
    int L = readInt();
    if (L <= 0) return 0;
    parent.assign((size_t)ROWS * COLS, -1);
    dsuSize.assign((size_t)ROWS * COLS, 1);
    for (int i = 0; i < ROWS * W; i++) nxtArr[i] = i;
    string out;
    out.reserve((size_t)L * 2);
    for (int qi = 0; qi < L; qi++) {
        int t = readInt();
        int x1 = readInt(), y1 = readInt(), x2 = readInt(), y2 = readInt();
        if (t == 0) {
            if (x1 > x2) { int tmp = x1; x1 = x2; x2 = tmp; }
            if (y1 > y2) { int tmp = y1; y1 = y2; y2 = tmp; }
            --x1; --x2; --y1; --y2;
            for (int x = x1; x <= x2; x++) {
                int base = x * W;
                int pos = findNext(base + y1);
                int end = base + y2;
                int rowBase = x * COLS;
                while (pos <= end) {
                    int y = pos - base;
                    int id = rowBase + y;
                    parent[id] = id;
                    dsuSize[id] = 1;
                    if (x > 0) { int nb = id - COLS; if (parent[nb] != -1) unite(id, nb); }
                    if (x + 1 < ROWS) { int nb = id + COLS; if (parent[nb] != -1) unite(id, nb); }
                    if (y > 0) { int nb = id - 1; if (parent[nb] != -1) unite(id, nb); }
                    if (y + 1 < COLS) { int nb = id + 1; if (parent[nb] != -1) unite(id, nb); }
                    nxtArr[pos] = findNext(pos + 1);
                    pos = findNext(pos);
                }
            }
        } else {
            --x1; --y1; --x2; --y2;
            int a = x1 * COLS + y1;
            int b = x2 * COLS + y2;
            bool ok = false;
            if (parent[a] != -1 && parent[b] != -1) ok = (findp(a) == findp(b));
            out.push_back(ok ? '1' : '0');
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
