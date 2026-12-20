#include <bits/stdc++.h>
using namespace std;

/* ---------- fast input ---------- */
static char *inBuf = NULL;
static size_t inPos = 0, inLen = 0;

static void initInput(void) {
    const size_t SZ = 1u << 25;
    inBuf = (char *)malloc(SZ);
    inLen = (inBuf != NULL) ? fread(inBuf, 1, SZ, stdin) : 0;
    inPos = 0;
}

static inline int readInt(void) {
    while (inPos < inLen && (inBuf[inPos] < '0' || inBuf[inPos] > '9')) ++inPos;
    int x = 0;
    while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') {
        x = x * 10 + (inBuf[inPos] - '0');
        ++inPos;
    }
    return x;
}

/* ---------- fast output ---------- */
static char *outBuf = NULL;
static size_t outPos = 0;

static inline void outStr(const char *s) {
    while (*s != '\0') outBuf[outPos++] = *s++;
}

static inline void outLL(long long x) {
    char tmp[24];
    int len = 0;
    if (x == 0) {
        outBuf[outPos++] = '0';
        return;
    }
    while (x > 0) {
        tmp[len++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (len > 0) outBuf[outPos++] = tmp[--len];
}

static inline void outNL(void) { outBuf[outPos++] = '\n'; }

/* ---------- persistent segment tree on the value domain ---------- */
static int *pstL = NULL, *pstR = NULL, *pstC = NULL, *pstS = NULL;
static int pstTot = 0;

static int pstInsert(int prev, int l, int r, int pos, int val) {
    int cur = ++pstTot;
    pstL[cur] = pstL[prev];
    pstR[cur] = pstR[prev];
    pstC[cur] = pstC[prev] + 1;
    pstS[cur] = pstS[prev] + val;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) pstL[cur] = pstInsert(pstL[prev], l, mid, pos, val);
    else pstR[cur] = pstInsert(pstR[prev], mid + 1, r, pos, val);
    return cur;
}

/* minimal count of the largest books inside (rootA, rootB] reaching need.
   The caller guarantees the whole range can reach need. */
static long long pstQuery(int rootB, int rootA, long long need) {
    int l = 1, r = 1000;
    long long picked = 0;
    int u = rootB, v = rootA;
    while (l < r) {
        int mid = (l + r) >> 1;
        int ur = pstR[u], vr = pstR[v];
        long long sumR = (long long)pstS[ur] - (long long)pstS[vr];
        if (sumR >= need) {
            u = ur;
            v = vr;
            l = mid + 1;
        } else {
            need -= sumR;
            picked += (long long)pstC[ur] - (long long)pstC[vr];
            u = pstL[u];
            v = pstL[v];
            r = mid;
        }
    }
    picked += (need + l - 1) / l;
    return picked;
}

int main(void) {
    initInput();
    int R = readInt();
    int C = readInt();
    int M = readInt();

    outBuf = (char *)malloc((size_t)M * 16 + 64);

    if (R == 1) {
        /* ---- one row: prefix versions of a segment tree on values ---- */
        int n = C;
        int cap = n * 12 + 64;
        pstL = new int[cap]();
        pstR = new int[cap]();
        pstC = new int[cap]();
        pstS = new int[cap]();
        pstTot = 0;

        vector<int> rt(n + 1, 0);
        for (int j = 1; j <= n; ++j) {
            int v = readInt();
            rt[j] = pstInsert(rt[j - 1], 1, 1000, v, v);
        }

        for (int q = 0; q < M; ++q) {
            int x1 = readInt();
            int y1 = readInt();
            int x2 = readInt();
            int y2 = readInt();
            long long H = (long long)readInt();
            (void)x1;
            (void)x2;
            int b = rt[y2], a = rt[y1 - 1];
            long long total = (long long)pstS[b] - (long long)pstS[a];
            if (total < H) {
                outStr("Poor QLW");
                outNL();
            } else {
                outLL(pstQuery(b, a, H));
                outNL();
            }
        }
    } else {
        /* ---- small grid: 3D prefix sums over value levels ---- */
        int stride = C + 1;
        vector<int> grid((size_t)(R + 1) * (size_t)stride, 0);
        int maxv = 0;
        for (int i = 1; i <= R; ++i) {
            for (int j = 1; j <= C; ++j) {
                int v = readInt();
                grid[(size_t)i * stride + j] = v;
                if (v > maxv) maxv = v;
            }
        }
        int K = maxv + 2;
        size_t plane = (size_t)(R + 1) * (size_t)stride;
        vector<unsigned short> cntArr((size_t)K * plane, 0);
        vector<int> sumArr((size_t)K * plane, 0);

        for (int k = 1; k <= maxv; ++k) {
            unsigned short *cp = cntArr.data() + (size_t)k * plane;
            int *sp = sumArr.data() + (size_t)k * plane;
            for (int i = 1; i <= R; ++i) {
                const int *prow = grid.data() + (size_t)i * stride;
                unsigned short *crow = cp + (size_t)i * stride;
                unsigned short *cprev = cp + (size_t)(i - 1) * stride;
                int *srow = sp + (size_t)i * stride;
                int *sprev = sp + (size_t)(i - 1) * stride;
                for (int j = 1; j <= C; ++j) {
                    int v = prow[j];
                    int c = (int)cprev[j] + (int)crow[j - 1] - (int)cprev[j - 1];
                    int s = sprev[j] + srow[j - 1] - sprev[j - 1];
                    if (v >= k) {
                        ++c;
                        s += v;
                    }
                    crow[j] = (unsigned short)c;
                    srow[j] = s;
                }
            }
        }

        /* rectangle sum / count of books with value >= k */
        for (int q = 0; q < M; ++q) {
            int x1 = readInt();
            int y1 = readInt();
            int x2 = readInt();
            int y2 = readInt();
            long long H = (long long)readInt();

            size_t r2 = (size_t)x2 * stride;
            size_t r1 = (size_t)(x1 - 1) * stride;
            size_t c2 = (size_t)y2;
            size_t c1 = (size_t)(y1 - 1);

            const int *spAll = sumArr.data();
            const unsigned short *cpAll = cntArr.data();

#define RECT_SUM(kk) (spAll[(size_t)(kk) * plane + r2 + c2] - spAll[(size_t)(kk) * plane + r1 + c2] \
                      - spAll[(size_t)(kk) * plane + r2 + c1] + spAll[(size_t)(kk) * plane + r1 + c1])
#define RECT_CNT(kk) ((int)cpAll[(size_t)(kk) * plane + r2 + c2] - (int)cpAll[(size_t)(kk) * plane + r1 + c2] \
                      - (int)cpAll[(size_t)(kk) * plane + r2 + c1] + (int)cpAll[(size_t)(kk) * plane + r1 + c1])

            if ((long long)RECT_SUM(1) < H) {
                outStr("Poor QLW");
                outNL();
                continue;
            }
            int lo = 1, hi = maxv, best = 1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                if ((long long)RECT_SUM(mid) >= H) {
                    best = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }
            long long rest = H - (long long)RECT_SUM(best + 1);
            long long ans = (long long)RECT_CNT(best + 1) + (rest + best - 1) / best;
            outLL(ans);
            outNL();

#undef RECT_SUM
#undef RECT_CNT
        }
    }

    fwrite(outBuf, 1, outPos, stdout);
    return 0;
}
