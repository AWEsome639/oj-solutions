/*
 * P3825 [NOI2017] Game -- 2-SAT over the 2^d states of x-tracks.
 * Fixed-track implication edges are built once (CSR); each mask rebuilds only
 * rules touching an x-track and runs iterative Tarjan SCC with global
 * timestamps. A static-only contradiction short-circuits to -1; SCC popping
 * aborts as soon as a variable and its negation meet.
 */
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int MAXM = 100005;
static const int MAXV = 100005;
static const int MAXE = 400005;

static char inBuf[1 << 22];
static int inLen = 0, inPos = 0;

static inline int gc() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline int readUpper() {
    int c = gc();
    while (c != -1 && !(c >= 'A' && c <= 'C')) c = gc();
    return c;
}

int n, d, m;
char S[MAXN];
int xbitOf[MAXN];
int xpos[32];
int qa[MAXM], qb[MAXM], qha[MAXM], qhb[MAXM];
int al[MAXN][2];
int dynIdx[MAXM];

int headD[MAXV], toD[MAXE], nxtD[MAXE], ecntD;
int touched[MAXV], touchedCnt;
static inline void addD(int u, int v) {
    if (headD[u] == 0) touched[touchedCnt++] = u;
    ++ecntD;
    toD[ecntD] = v;
    nxtD[ecntD] = headD[u];
    headD[u] = ecntD;
}

/* static CSR */
int startS[MAXV + 1], adjS[MAXE], curS[MAXV];
int seU[MAXE], seV[MAXE], seCnt;

int dfn[MAXV], low[MAXV], comp[MAXV];
char inStk[MAXV];
int itS[MAXV], ptrD[MAXV];
int stk[MAXV], callStk[MAXV];
int globalTimer, sccCnt, stkTop;

int tarjan(int V, int base, const int *ord) {
    stkTop = 0;
    for (int si = 0; si < V; ++si) {
        int s = ord[si];
        if (dfn[s] > base) continue;
        int sp = 0;
        dfn[s] = low[s] = ++globalTimer;
        itS[s] = startS[s];
        ptrD[s] = headD[s];
        stk[stkTop++] = s;
        inStk[s] = 1;
        callStk[sp++] = s;

        while (sp > 0) {
            int u = callStk[sp - 1];
            int e = ptrD[u];
            if (e) {
                ptrD[u] = nxtD[e];
                int v = toD[e];
                if (dfn[v] <= base) {
                    dfn[v] = low[v] = ++globalTimer;
                    itS[v] = startS[v];
                    ptrD[v] = headD[v];
                    stk[stkTop++] = v;
                    inStk[v] = 1;
                    callStk[sp++] = v;
                } else if (inStk[v] && dfn[v] < low[u]) {
                    low[u] = dfn[v];
                }
                continue;
            }
            if (itS[u] < startS[u + 1]) {
                int v = adjS[itS[u]++];
                if (dfn[v] <= base) {
                    dfn[v] = low[v] = ++globalTimer;
                    itS[v] = startS[v];
                    ptrD[v] = headD[v];
                    stk[stkTop++] = v;
                    inStk[v] = 1;
                    callStk[sp++] = v;
                } else if (inStk[v] && dfn[v] < low[u]) {
                    low[u] = dfn[v];
                }
                continue;
            }
            --sp;
            if (low[u] == dfn[u]) {
                ++sccCnt;
                int v;
                int bad = 0;
                do {
                    v = stk[--stkTop];
                    inStk[v] = 0;
                    comp[v] = sccCnt;
                    if (comp[v ^ 1] == sccCnt) bad = 1;
                } while (v != u);
                if (bad) {
                    for (int i = 0; i < stkTop; ++i) inStk[stk[i]] = 0;
                    return 0;
                }
            }
            if (sp > 0) {
                int p = callStk[sp - 1];
                if (low[u] < low[p]) low[p] = low[u];
            }
        }
    }
    return 1;
}

int main() {
    n = readInt();
    d = readInt();
    if (n <= 0) return 0;
    {
        int c = gc();
        while (c != -1 && !(c == 'a' || c == 'b' || c == 'c' || c == 'x')) c = gc();
        for (int i = 0; i < n; ++i) { S[i] = (char)c; c = gc(); }
    }
    m = readInt();
    for (int k = 0; k < m; ++k) {
        qa[k] = readInt() - 1;
        qha[k] = readUpper() - 'A';
        qb[k] = readInt() - 1;
        qhb[k] = readUpper() - 'A';
    }
    int xcnt = 0;
    for (int i = 0; i < n; ++i) {
        if (S[i] == 'x') { xbitOf[i] = xcnt; xpos[xcnt++] = i; }
        else {
            xbitOf[i] = -1;
            char t = S[i];
            if (t == 'a') { al[i][0] = 1; al[i][1] = 2; }
            else if (t == 'b') { al[i][0] = 0; al[i][1] = 2; }
            else { al[i][0] = 0; al[i][1] = 1; }
        }
    }

    int dynCnt = 0;
    seCnt = 0;
    for (int k = 0; k < m; ++k) {
        int pi = qa[k], pj = qb[k];
        if (xbitOf[pi] >= 0 || xbitOf[pj] >= 0) { dynIdx[dynCnt++] = k; continue; }
        int u;
        if (qha[k] == al[pi][0]) u = 2 * pi;
        else if (qha[k] == al[pi][1]) u = 2 * pi + 1;
        else continue;
        int v;
        if (qhb[k] == al[pj][0]) v = 2 * pj;
        else if (qhb[k] == al[pj][1]) v = 2 * pj + 1;
        else v = -1;
        if (v < 0) { seU[seCnt] = u; seV[seCnt] = u ^ 1; ++seCnt; }
        else {
            seU[seCnt] = u; seV[seCnt] = v; ++seCnt;
            seU[seCnt] = v ^ 1; seV[seCnt] = u ^ 1; ++seCnt;
        }
    }

    int V = 2 * n;
    for (int i = 0; i <= V; ++i) startS[i] = 0;
    for (int e = 0; e < seCnt; ++e) ++startS[seU[e] + 1];
    for (int i = 0; i < V; ++i) startS[i + 1] += startS[i];
    for (int i = 0; i < V; ++i) curS[i] = startS[i];
    for (int e = 0; e < seCnt; ++e) adjS[curS[seU[e]]++] = seV[e];

    static int ord[MAXV];
    int ordN = 0;
    for (int r = 0; r < xcnt; ++r) {
        ord[ordN++] = 2 * xpos[r];
        ord[ordN++] = 2 * xpos[r] + 1;
    }
    static char isXNode[MAXV];
    for (int r = 0; r < xcnt; ++r) { isXNode[2 * xpos[r]] = 1; isXNode[2 * xpos[r] + 1] = 1; }
    for (int i = 0; i < V; ++i) if (!isXNode[i]) ord[ordN++] = i;

    /* static-only implication graph unsat => every mask unsat */
    if (!tarjan(V, globalTimer, ord)) {
        fputs("-1\n", stdout);
        return 0;
    }

    int limit = 1 << xcnt;
    char ans[MAXN + 2];

    for (int mask = limit - 1; mask >= 0; --mask) {
        for (int r = 0; r < xcnt; ++r) {
            int i = xpos[r];
            if ((mask >> r) & 1) { al[i][0] = 0; al[i][1] = 2; }
            else { al[i][0] = 1; al[i][1] = 2; }
        }
        ecntD = 0;
        for (int kk = 0; kk < dynCnt; ++kk) {
            int k = dynIdx[kk];
            int pi = qa[k], pj = qb[k];
            int u;
            if (qha[k] == al[pi][0]) u = 2 * pi;
            else if (qha[k] == al[pi][1]) u = 2 * pi + 1;
            else continue;
            int v;
            if (qhb[k] == al[pj][0]) v = 2 * pj;
            else if (qhb[k] == al[pj][1]) v = 2 * pj + 1;
            else v = -1;
            if (v < 0) addD(u, u ^ 1);
            else { addD(u, v); addD(v ^ 1, u ^ 1); }
        }

        int base = globalTimer;
        bool ok = tarjan(V, base, ord) != 0;

        for (int r = 0; r < touchedCnt; ++r) headD[touched[r]] = 0;
        touchedCnt = 0;

        if (!ok) continue;
        for (int i = 0; i < n; ++i) {
            int c = (comp[2 * i] < comp[2 * i + 1]) ? al[i][0] : al[i][1];
            ans[i] = (char)('A' + c);
        }
        ans[n] = '\0';
        fputs(ans, stdout);
        fputc('\n', stdout);
        return 0;
    }
    fputs("-1\n", stdout);
    return 0;
}
