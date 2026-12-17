#include <bits/stdc++.h>
using namespace std;

static const int INBUF = 1 << 20;
static char inbuf[INBUF];
static int inpos = 0, inlen = 0;

static inline int getch() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, INBUF, stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return (unsigned char)inbuf[inpos++];
}

static bool readInt(int &out) {
    int c = getch();
    while (c != -1 && c <= ' ') c = getch();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') { sign = -1; c = getch(); }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getch();
    }
    out = x * sign;
    return true;
}

static const int OUTBUF = 1 << 20;
static char outbuf[OUTBUF];
static int outpos = 0;

static inline void putch(char c) {
    if (outpos >= OUTBUF) {
        fwrite(outbuf, 1, outpos, stdout);
        outpos = 0;
    }
    outbuf[outpos++] = c;
}

static void writeInt(int x) {
    if (x == 0) { putch('0'); putch('\n'); return; }
    char tmp[16];
    int len = 0;
    while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
    while (len > 0) putch(tmp[--len]);
    putch('\n');
}

int main() {
    int n;
    if (!readInt(n)) return 0;
    int m2 = 2 * (n - 1);
    vector<int> head(n + 1, -1);
    vector<int> to(m2);
    vector<int> nxt(m2);
    vector<int> deg(n + 1, 0);
    int ec = 0;
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        readInt(a);
        readInt(b);
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
        deg[a]++; deg[b]++;
    }
    vector<int> parent(n + 1, 0);
    vector<int> stk(n);
    int top = 0;
    parent[1] = 0;
    stk[top++] = 1;
    while (top > 0) {
        int v = stk[--top];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == parent[v]) continue;
            parent[u] = v;
            stk[top++] = u;
        }
    }
    vector<int> struckChild(n + 1, 0);
    vector<unsigned char> struck(n + 1, 0);
    int nonStruck = n;
    int goodEdges = n - 1;
    int m;
    readInt(m);
    for (int qi = 0; qi < m; qi++) {
        int z;
        readInt(z);
        if (z > 0) {
            int v = z;
            int p = parent[v];
            int s = struckChild[v] + ((p != 0 && struck[p]) ? 1 : 0);
            goodEdges -= deg[v] - s;
            nonStruck--;
            struck[v] = 1;
            if (p != 0) struckChild[p]++;
        } else {
            int v = -z;
            int p = parent[v];
            int s = struckChild[v] + ((p != 0 && struck[p]) ? 1 : 0);
            goodEdges += deg[v] - s;
            nonStruck++;
            struck[v] = 0;
            if (p != 0) struckChild[p]--;
        }
        writeInt(nonStruck - goodEdges);
    }
    if (outpos > 0) fwrite(outbuf, 1, outpos, stdout);
    return 0;
}
