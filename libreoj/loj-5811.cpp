#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static inline char gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen <= 0) return 0;
    }
    return ibuf[ipos++];
}

static inline long long readLongLong() {
    char c;
    do { c = gc(); } while (c && c <= ' ');
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return neg ? -x : x;
}

static inline int readInt() {
    return (int)readLongLong();
}

struct OutBuf {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int len;
    OutBuf() : len(0) {}
    ~OutBuf() { flush(); }
    inline void flush() {
        if (len) { fwrite(buf, 1, len, stdout); len = 0; }
    }
    inline void putChar(char c) {
        if (len == SZ) flush();
        buf[len++] = c;
    }
    inline void writeLongLong(long long x) {
        if (x == 0) { putChar('0'); return; }
        if (x < 0) { putChar('-'); x = -x; }
        char tmp[24];
        int p = 0;
        while (x > 0) { tmp[p++] = (char)('0' + (int)(x % 10)); x /= 10; }
        while (p > 0) putChar(tmp[--p]);
    }
} out;

struct JumpsR {
    int v[5];
    long long k[5];
};
struct JumpsL {
    int v[5];
    long long k[5];
};

static const long long INF = (1LL << 62);

int main() {
    freopen("brave.in", "r", stdin);
    freopen("brave.out", "w", stdout);

    int c = readInt(), t = readInt();
    (void)c;
    for (int tc = 0; tc < t; ++tc) {
        int n = readInt(), q = readInt();
        vector<int> A(n + 2, 0);
        vector<long long> S(n + 2, 0);
        for (int i = 1; i <= n; ++i) {
            A[i] = readInt();
            S[i] = S[i - 1] + (long long)A[i];
        }
        vector<long long> X(n + 2, 0);
        for (int i = 1; i <= n; ++i) X[i] = readLongLong();

        vector<long long> keyR(n + 2), keyL(n + 2);
        for (int i = 1; i <= n; ++i) {
            keyR[i] = (long long)A[i] - S[i - 1];
            keyL[i] = (long long)A[i] + S[i];
        }
        keyR[n + 1] = INF;
        keyL[0] = INF;

        vector<int> nxtR(n + 2, n + 1), nxtL(n + 2, 0);
        vector<int> stk(n + 2);
        int top = 0;
        for (int i = n; i >= 1; --i) {
            while (top > 0 && keyR[stk[top - 1]] <= keyR[i]) --top;
            nxtR[i] = (top > 0) ? stk[top - 1] : n + 1;
            stk[top++] = i;
        }
        nxtR[n + 1] = n + 1;

        top = 0;
        for (int i = 1; i <= n; ++i) {
            while (top > 0 && keyL[stk[top - 1]] <= keyL[i]) --top;
            nxtL[i] = (top > 0) ? stk[top - 1] : 0;
            stk[top++] = i;
        }
        nxtL[0] = 0;

        vector<JumpsR> upR(n + 2);
        vector<JumpsL> upL(n + 2);
        for (int k = 0; k < 5; ++k) { upR[n + 1].v[k] = n + 1; upR[n + 1].k[k] = INF; }
        for (int i = n; i >= 1; --i) {
            upR[i].v[0] = nxtR[i];
            upR[i].k[0] = keyR[nxtR[i]];
            for (int k = 1; k < 5; ++k) {
                int mid = upR[i].v[k - 1];
                upR[i].v[k] = upR[mid].v[k - 1];
                upR[i].k[k] = keyR[upR[i].v[k]];
            }
        }
        for (int k = 0; k < 5; ++k) { upL[0].v[k] = 0; upL[0].k[k] = INF; }
        for (int i = 1; i <= n; ++i) {
            upL[i].v[0] = nxtL[i];
            upL[i].k[0] = keyL[nxtL[i]];
            for (int k = 1; k < 5; ++k) {
                int mid = upL[i].v[k - 1];
                upL[i].v[k] = upL[mid].v[k - 1];
                upL[i].k[k] = keyL[upL[i].v[k]];
            }
        }

        for (int qi = 0; qi < q; ++qi) {
            long long b0 = readLongLong();
            long long y = readLongLong();
            long long rem = readLongLong();

            // lower_bound: first index with X[index] >= y (y is never equal to some X[i])
            int lo = 1, hi = n + 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (mid <= n && X[mid] < y) lo = mid + 1;
                else hi = mid;
            }
            int r = lo;
            int l = r - 1;

            long long P = b0;
            long long pos = y;
            int dir = 1;
            int zeroCnt = 0;

            while (true) {
                if (dir == 1) {
                    if (r == n + 1) break;
                    long long C = P - S[r - 1];
                    int s;
                    if (keyR[r] > C) s = r;
                    else {
                        int u = r;
                        if (upR[u].k[4] <= C) u = upR[u].v[4];
                        if (upR[u].k[3] <= C) u = upR[u].v[3];
                        if (upR[u].k[2] <= C) u = upR[u].v[2];
                        if (upR[u].k[1] <= C) u = upR[u].v[1];
                        if (upR[u].k[0] <= C) u = upR[u].v[0];
                        s = upR[u].v[0];
                    }
                    if (s <= n) {
                        long long reachS = X[s] - pos;
                        if (rem < X[r] - pos) break;
                        if (rem >= reachS) {
                            if (s > r) {
                                P += S[s - 1] - S[r - 1];
                                zeroCnt = 0;
                            } else {
                                ++zeroCnt;
                            }
                            if (rem == reachS || zeroCnt >= 2) break;
                            rem -= reachS;
                            pos = X[s];
                            r = s;
                            dir = -1;
                            continue;
                        } else {
                            long long lim = pos + rem;
                            // upper_bound count <= lim, gives index q (1-based)
                            int a2 = 1, b2 = n + 1;
                            while (a2 < b2) {
                                int mid = (a2 + b2) >> 1;
                                if (X[mid] <= lim) a2 = mid + 1;
                                else b2 = mid;
                            }
                            int qidx = a2 - 1;
                            P += S[qidx] - S[r - 1];
                            zeroCnt = 0;
                            break;
                        }
                    } else {
                        if (rem < X[r] - pos) break;
                        long long last = X[n] - pos;
                        if (rem >= last) {
                            P += S[n] - S[r - 1];
                            zeroCnt = 0;
                            break;
                        } else {
                            long long lim = pos + rem;
                            int a2 = 1, b2 = n + 1;
                            while (a2 < b2) {
                                int mid = (a2 + b2) >> 1;
                                if (X[mid] <= lim) a2 = mid + 1;
                                else b2 = mid;
                            }
                            int qidx = a2 - 1;
                            P += S[qidx] - S[r - 1];
                            zeroCnt = 0;
                            break;
                        }
                    }
                } else {
                    if (l == 0) break;
                    long long D = P + S[l];
                    int s;
                    if (keyL[l] > D) s = l;
                    else {
                        int u = l;
                        if (upL[u].k[4] <= D) u = upL[u].v[4];
                        if (upL[u].k[3] <= D) u = upL[u].v[3];
                        if (upL[u].k[2] <= D) u = upL[u].v[2];
                        if (upL[u].k[1] <= D) u = upL[u].v[1];
                        if (upL[u].k[0] <= D) u = upL[u].v[0];
                        s = upL[u].v[0];
                    }
                    if (s >= 1) {
                        long long reachS = pos - X[s];
                        if (rem < pos - X[l]) break;
                        if (rem >= reachS) {
                            if (s < l) {
                                P += S[l] - S[s];
                                zeroCnt = 0;
                            } else {
                                ++zeroCnt;
                            }
                            if (rem == reachS || zeroCnt >= 2) break;
                            rem -= reachS;
                            pos = X[s];
                            l = s;
                            dir = 1;
                            continue;
                        } else {
                            long long th = pos - rem;
                            int a2 = 1, b2 = n + 1;
                            while (a2 < b2) {
                                int mid = (a2 + b2) >> 1;
                                if (X[mid] < th) a2 = mid + 1;
                                else b2 = mid;
                            }
                            int qidx = a2;
                            P += S[l] - S[qidx - 1];
                            zeroCnt = 0;
                            break;
                        }
                    } else {
                        if (rem < pos - X[l]) break;
                        if (rem >= pos - X[1]) {
                            P += S[l];
                            zeroCnt = 0;
                            break;
                        } else {
                            long long th = pos - rem;
                            int a2 = 1, b2 = n + 1;
                            while (a2 < b2) {
                                int mid = (a2 + b2) >> 1;
                                if (X[mid] < th) a2 = mid + 1;
                                else b2 = mid;
                            }
                            int qidx = a2;
                            P += S[l] - S[qidx - 1];
                            zeroCnt = 0;
                            break;
                        }
                    }
                }
            }

            if (qi > 0) out.putChar(' ');
            out.writeLongLong(P);
        }
        out.putChar('\n');
    }
    out.flush();
    return 0;
}
