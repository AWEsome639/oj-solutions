#include <bits/stdc++.h>

static const int MAXONE = 5000;
static const int MAXM = 505;
static const int MAXNODE = MAXONE + MAXM + 10;

static const int MAXBUF = 1 << 20;
static char ibuf[MAXBUF];
static size_t ilen = 0, ipos = 0;

static inline char getChar() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, MAXBUF, stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int x = 0;
    char c = getChar();
    while (c < '0' || c > '9') {
        if (c == 0) return x;
        c = getChar();
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getChar();
    }
    return x;
}

int totalNodes = 0;
int U[MAXNODE], D[MAXNODE], L[MAXNODE], R[MAXNODE];
int colOf[MAXNODE], rowOf[MAXNODE];
int SZ[MAXM];
int ans[505];
int answerLen = 0;

static inline void initDLX(int m) {
    for (int i = 0; i <= m; ++i) {
        U[i] = D[i] = i;
        L[i] = (i == 0) ? m : i - 1;
        R[i] = (i == m) ? 0 : i + 1;
        SZ[i] = 0;
    }
    totalNodes = m;
}

static inline void insertNode(int r, int c) {
    ++totalNodes;
    int p = totalNodes;
    rowOf[p] = r;
    colOf[p] = c;
    ++SZ[c];
    U[p] = U[c];
    D[p] = c;
    D[U[c]] = p;
    U[c] = p;
}

static inline void cover(int c) {
    R[L[c]] = R[c];
    L[R[c]] = L[c];
    for (int i = D[c]; i != c; i = D[i]) {
        for (int j = R[i]; j != i; j = R[j]) {
            U[D[j]] = U[j];
            D[U[j]] = D[j];
            --SZ[colOf[j]];
        }
    }
}

static inline void uncover(int c) {
    for (int i = U[c]; i != c; i = U[i]) {
        for (int j = L[i]; j != i; j = L[j]) {
            ++SZ[colOf[j]];
            U[D[j]] = j;
            D[U[j]] = j;
        }
    }
    R[L[c]] = c;
    L[R[c]] = c;
}

static bool dance(int depth) {
    if (R[0] == 0) {
        answerLen = depth;
        return true;
    }
    int c = R[0];
    for (int j = R[0]; j != 0; j = R[j]) {
        if (SZ[j] < SZ[c]) c = j;
    }
    if (SZ[c] == 0) return false;
    cover(c);
    for (int r = D[c]; r != c; r = D[r]) {
        ans[depth] = rowOf[r];
        for (int j = R[r]; j != r; j = R[j]) cover(colOf[j]);
        if (dance(depth + 1)) return true;
        for (int j = L[r]; j != r; j = L[j]) uncover(colOf[j]);
    }
    uncover(c);
    return false;
}

int main() {
    int n = readInt();
    int m = readInt();
    initDLX(m);

    for (int i = 1; i <= n; ++i) {
        int first = 0;
        for (int j = 1; j <= m; ++j) {
            char ch = getChar();
            while (ch != '0' && ch != '1') {
                if (ch == 0) return 0;
                ch = getChar();
            }
            if (ch == '1') {
                int p = totalNodes + 1;
                insertNode(i, j);
                if (first == 0) {
                    first = p;
                    L[p] = p;
                    R[p] = p;
                } else {
                    L[p] = L[first];
                    R[p] = first;
                    R[L[first]] = p;
                    L[first] = p;
                }
            }
        }
    }

    if (!dance(0)) {
        puts("No Solution!");
        return 0;
    }

    for (int i = 0; i < answerLen; ++i) {
        if (i) putchar(' ');
        printf("%d", ans[i]);
    }
    putchar('\n');
    return 0;
}
