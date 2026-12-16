#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000000 + 5;

static int c[MAXN];
static int Lpos[MAXN];
static int posIdx[MAXN];
static int f[MAXN];
static int cntLeft[MAXN];
static int cntRight[MAXN];
static unsigned char canMeet[MAXN];

static char inBuf[1 << 20];
static size_t inPos = 0, inLen = 0;
static inline char readChar() {
    if (inPos == inLen) {
        inLen = fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen == 0) return 0;
    }
    return inBuf[inPos++];
}
static inline int readInt() {
    char ch = readChar();
    while (ch <= ' ' && ch) ch = readChar();
    int val = 0;
    while (ch >= '0' && ch <= '9') {
        val = val * 10 + (ch - '0');
        ch = readChar();
    }
    return val;
}

static char outBuf[1 << 20];
static size_t outLen = 0;
static inline void flushOut() {
    if (outLen) { fwrite(outBuf, 1, outLen, stdout); outLen = 0; }
}
static inline void putChar(char ch) {
    if (outLen == sizeof(outBuf)) flushOut();
    outBuf[outLen++] = ch;
}
static inline void putInt(int v) {
    char tmp[16];
    int len = 0;
    do { tmp[len++] = (char)('0' + v % 10); v /= 10; } while (v > 0);
    while (len > 0) putChar(tmp[--len]);
}

int main() {
    int n = readInt();
    int k = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; i++) c[i] = readInt();
    int m = readInt();
    int l = readInt();
    int meetColor = 0;
    for (int t = 1; t <= m; t++) {
        int v = readInt();
        posIdx[v] = t;
        if (t == m) meetColor = v;
    }

    // Lpos[i] = maximum position of x_1 among chains matching x_1..x_m inside c[1..i].
    for (int i = 1; i <= n; i++) {
        int t = posIdx[c[i]];
        if (t) {
            if (t == 1) f[1] = i;
            else f[t] = f[t - 1];
        }
        Lpos[i] = f[m];
    }

    fill(posIdx, posIdx + k + 1, 0);
    for (int t = 1; t <= l; t++) {
        int v = readInt();
        posIdx[v] = t;
    }

    // cntLeft initially counts all positions in c[1..n]; cntRight starts empty.
    for (int i = 1; i <= n; i++) cntLeft[c[i]]++;
    int a = n;          // prefix currently counted: [1, a]
    int b = n + 1;      // suffix currently counted: [b, n]
    int common = 0;     // colors present in both counted ranges
    int ansCount = 0;

    // f[t] for R pass holds the minimal position of y_1 among chains y_1..y_t
    // inside the current suffix, or n+1 if no such chain exists.
    for (int t = 0; t <= l; t++) f[t] = n + 1;

    for (int i = n; i >= 1; i--) {
        int t = posIdx[c[i]];
        if (t) {
            if (t == 1) f[1] = i;
            else f[t] = f[t - 1];
        }
        int R = f[l];

        int targetA = (Lpos[i] > 0 ? Lpos[i] - 1 : 0);
        while (a > targetA) {
            int col = c[a];
            if (cntLeft[col] == 1 && cntRight[col] > 0) common--;
            cntLeft[col]--;
            a--;
        }
        int targetB = (R <= n ? R + 1 : n + 1);
        while (b > targetB) {
            b--;
            int col = c[b];
            if (cntRight[col] == 0 && cntLeft[col] > 0) common++;
            cntRight[col]++;
        }

        if (c[i] == meetColor && Lpos[i] > 0 && R <= n && common > 0) {
            canMeet[i] = 1;
            ansCount++;
        }
    }

    putInt(ansCount);
    putChar('\n');
    int first = 1;
    for (int i = 1; i <= n; i++) {
        if (canMeet[i]) {
            if (!first) putChar(' ');
            putInt(i);
            first = 0;
        }
    }
    putChar('\n');
    flushOut();
    return 0;
}
