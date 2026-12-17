#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char buf[BUFSIZE];
static int bufpos = 0, buflen = 0;

static inline int readInt() {
    char c;
    for (;;) {
        if (bufpos >= buflen) {
            buflen = (int)fread(buf, 1, BUFSIZE, stdin);
            bufpos = 0;
            if (buflen <= 0) return 0;
        }
        c = buf[bufpos];
        if (c > ' ') break;
        ++bufpos;
    }
    int x = 0;
    for (;;) {
        if (bufpos >= buflen) {
            buflen = (int)fread(buf, 1, BUFSIZE, stdin);
            bufpos = 0;
            if (buflen <= 0) break;
        }
        c = buf[bufpos];
        if (c <= ' ') break;
        x = x * 10 + (c - '0');
        ++bufpos;
    }
    return x;
}

int main() {
    int n = readInt(), m = readInt(), x = readInt(), y = readInt();
    vector<long long> dOrig(x + 1);
    for (int i = 1; i <= x; i++) dOrig[i] = readInt();
    vector<int> mapP(y + 1, -1), mapQ(x + 1, -1);
    vector<int> A(n), B(n);
    vector<int> freqP, freqQ;
    vector<long long> dval;
    freqP.reserve(min(n, y) + 1);
    freqQ.reserve(min(n, x) + 1);
    dval.reserve(min(n, x) + 1);
    int P = 0, T = 0;
    for (int i = 0; i < n; i++) {
        int a = readInt(), b = readInt();
        int pa = mapP[a];
        if (pa < 0) { pa = P++; mapP[a] = pa; freqP.push_back(0); }
        int qb = mapQ[b];
        if (qb < 0) { qb = T++; mapQ[b] = qb; freqQ.push_back(0); dval.push_back(dOrig[b]); }
        A[i] = pa; B[i] = qb;
        freqP[pa]++; freqQ[qb]++;
    }
    vector<int> ep, eq, ec;
    ep.reserve(min(m, 200000)); eq.reserve(min(m, 200000)); ec.reserve(min(m, 200000));
    for (int j = 0; j < m; j++) {
        int p = readInt(), q = readInt(), c = readInt();
        int pp = mapP[p], qq = mapQ[q];
        if (pp >= 0 && qq >= 0) {
            ep.push_back(pp); eq.push_back(qq); ec.push_back(c);
        }
    }
    int M = (int)ep.size();
    vector<int> degQ(T, 0);
    vector<long long> sumU(T, 0);
    for (int j = 0; j < M; j++) {
        int q = eq[j];
        degQ[q]++;
        sumU[q] += freqP[ep[j]];
    }
    vector<char> cached(T, 0);
    for (int q = 0; q < T; q++) {
        if (degQ[q] == 0) continue;
        long long scanCost = 2LL * freqQ[q] * degQ[q];
        long long cacheCost = 3LL * (sumU[q] + freqQ[q]);
        if (cacheCost < scanCost) cached[q] = 1;
    }
    vector<int> startQ(T + 1, 0);
    for (int q = 0; q < T; q++) startQ[q + 1] = startQ[q] + degQ[q];
    vector<int> curQ(startQ.begin(), startQ.end());
    vector<int> adjP(M), adjC(M);
    for (int j = 0; j < M; j++) {
        int q = eq[j];
        int idx = curQ[q]++;
        adjP[idx] = ep[j];
        adjC[idx] = ec[j];
    }
    vector<int> cntH(P, 0);
    for (int j = 0; j < M; j++) if (cached[eq[j]]) cntH[ep[j]]++;
    vector<int> startP(P + 1, 0);
    for (int p = 0; p < P; p++) startP[p + 1] = startP[p] + cntH[p];
    int MH = startP[P];
    vector<int> curP(startP.begin(), startP.end());
    vector<int> hq(MH), hc(MH);
    for (int j = 0; j < M; j++) {
        int q = eq[j];
        if (!cached[q]) continue;
        int p = ep[j];
        int idx = curP[p]++;
        hq[idx] = q;
        hc[idx] = ec[j];
    }
    const long long NEG = -(1LL << 60);
    vector<long long> g(P, NEG);
    vector<long long> hval(T, NEG);
    long long f = 0;
    for (int i = 0; i < n; i++) {
        int a = A[i], b = B[i];
        long long best = f;
        if (cached[b]) {
            long long hv = hval[b];
            if (hv > best) best = hv;
        } else {
            int e = startQ[b], ee = startQ[b + 1];
            for (; e < ee; e++) {
                long long cand = g[adjP[e]] + (long long)adjC[e];
                if (cand > best) best = cand;
            }
        }
        long long nf = best + dval[b];
        g[a] = f;
        int e = startP[a], ee = startP[a + 1];
        for (; e < ee; e++) {
            long long cand = f + (long long)hc[e];
            int q = hq[e];
            long long oldv = hval[q];
            hval[q] = cand > oldv ? cand : oldv;
        }
        f = nf;
    }
    printf("%lld\n", f);
    return 0;
}
