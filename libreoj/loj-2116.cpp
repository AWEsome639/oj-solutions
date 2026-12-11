#include <bits/stdc++.h>
using namespace std;

/* Shop.
   Centroid decomposition.  For every centroid the component is kept sorted by
   age together with prefix sums of the distance to the centroid; every child
   part is kept the same way (distances still measured to the parent centroid)
   so that a query is one inclusion-exclusion walk up the centroid tree. */

static const int MAXN = 150005;
static const int MAXENT = 6600005;

int n, q;
long long A;

int ageOf[MAXN];

int ghead[MAXN], gnxt[2 * MAXN], gto[2 * MAXN], gwt[2 * MAXN], gec = 0;

char removedArr[MAXN];
int szArr[MAXN], par2[MAXN], distArr[MAXN];
int parCd[MAXN];

int cStart[MAXN], cLen[MAXN], pStart[MAXN], pLen[MAXN];
static int poolAge[MAXENT];
static long long poolPref[MAXENT];
int poolCnt = 0;

vector<int> distUp[MAXN];

static inline int lbIdx(const int* a, int lo, int hi, int v) {
    while (lo < hi) { int mid = (lo + hi) >> 1; if (a[mid] < v) lo = mid + 1; else hi = mid; }
    return lo;
}

static inline int ubIdx(const int* a, int lo, int hi, int v) {
    while (lo < hi) { int mid = (lo + hi) >> 1; if (a[mid] <= v) lo = mid + 1; else hi = mid; }
    return lo;
}

vector<int> compBuf;
vector<int> bfsBuf;
vector<pair<int, int> > sortBuf;

int decompose(int entry) {
    /* gather the component */
    compBuf.clear();
    compBuf.push_back(entry);
    par2[entry] = 0;
    for (size_t i = 0; i < compBuf.size(); ++i) {
        int u = compBuf[i];
        for (int e = ghead[u]; e != -1; e = gnxt[e]) {
            int v = gto[e];
            if (v == par2[u] || removedArr[v]) continue;
            par2[v] = u;
            compBuf.push_back(v);
        }
    }
    int total = (int)compBuf.size();
    for (int i = 0; i < total; ++i) szArr[compBuf[i]] = 1;
    for (int i = total - 1; i > 0; --i) {
        int u = compBuf[i];
        szArr[par2[u]] += szArr[u];
    }
    int cent = entry;
    for (int i = 0; i < total; ++i) {
        int u = compBuf[i];
        int worst = total - szArr[u];
        for (int e = ghead[u]; e != -1; e = gnxt[e]) {
            int v = gto[e];
            if (removedArr[v] || par2[v] != u) continue;
            if (szArr[v] > worst) worst = szArr[v];
        }
        if (worst * 2 <= total) { cent = u; break; }
    }
    /* distances from the centroid */
    bfsBuf.clear();
    bfsBuf.push_back(cent);
    distArr[cent] = 0;
    par2[cent] = 0;
    for (size_t i = 0; i < bfsBuf.size(); ++i) {
        int u = bfsBuf[i];
        for (int e = ghead[u]; e != -1; e = gnxt[e]) {
            int v = gto[e];
            if (v == par2[u] || removedArr[v]) continue;
            par2[v] = u;
            distArr[v] = distArr[u] + gwt[e];
            bfsBuf.push_back(v);
        }
    }
    for (size_t i = 0; i < bfsBuf.size(); ++i) distUp[bfsBuf[i]].push_back(distArr[bfsBuf[i]]);
    /* the sorted array of the whole component */
    sortBuf.clear();
    for (size_t i = 0; i < bfsBuf.size(); ++i) sortBuf.push_back(make_pair(ageOf[bfsBuf[i]], distArr[bfsBuf[i]]));
    sort(sortBuf.begin(), sortBuf.end());
    {
        int st = poolCnt;
        poolPref[st] = 0;
        long long acc = 0;
        for (size_t i = 0; i < sortBuf.size(); ++i) {
            poolAge[st + 1 + (int)i] = sortBuf[i].first;
            poolPref[st + 1 + (int)i] = acc;
            acc += sortBuf[i].second;
        }
        poolPref[st + (int)sortBuf.size() + 1] = acc;
        poolCnt = st + (int)sortBuf.size() + 2;
        cStart[cent] = st;
        cLen[cent] = (int)sortBuf.size();
    }
    removedArr[cent] = 1;
    /* recurse into every part */
    for (int e = ghead[cent]; e != -1; e = gnxt[e]) {
        int w = gto[e];
        if (removedArr[w]) continue;
        /* collect the part, distances are still measured to cent */
        bfsBuf.clear();
        bfsBuf.push_back(w);
        par2[w] = cent;
        distArr[w] = gwt[e];
        for (size_t i = 0; i < bfsBuf.size(); ++i) {
            int u = bfsBuf[i];
            for (int ee = ghead[u]; ee != -1; ee = gnxt[ee]) {
                int v = gto[ee];
                if (v == par2[u] || removedArr[v]) continue;
                par2[v] = u;
                distArr[v] = distArr[u] + gwt[ee];
                bfsBuf.push_back(v);
            }
        }
        sortBuf.clear();
        for (size_t i = 0; i < bfsBuf.size(); ++i) sortBuf.push_back(make_pair(ageOf[bfsBuf[i]], distArr[bfsBuf[i]]));
        sort(sortBuf.begin(), sortBuf.end());
        int st = poolCnt;
        poolPref[st] = 0;
        long long acc = 0;
        for (size_t i = 0; i < sortBuf.size(); ++i) {
            poolAge[st + 1 + (int)i] = sortBuf[i].first;
            poolPref[st + 1 + (int)i] = acc;
            acc += sortBuf[i].second;
        }
        poolPref[st + (int)sortBuf.size() + 1] = acc;
        poolCnt = st + (int)sortBuf.size() + 2;
        int plen = (int)sortBuf.size();
        int child = (int)bfsBuf[0];
        int p = decompose(child);
        parCd[p] = cent;
        pStart[p] = st;
        pLen[p] = plen;
    }
    return cent;
}

int main() {
    if (scanf("%d %d %lld", &n, &q, &A) != 3) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &ageOf[i]);
    for (int i = 1; i <= n; ++i) ghead[i] = -1;
    for (int i = 0; i < n - 1; ++i) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        gto[gec] = b; gwt[gec] = c; gnxt[gec] = ghead[a]; ghead[a] = gec++;
        gto[gec] = a; gwt[gec] = c; gnxt[gec] = ghead[b]; ghead[b] = gec++;
    }
    decompose(1);

    long long prevAns = 0;
    string out;
    for (int i = 0; i < q; ++i) {
        int u;
        long long a, b;
        scanf("%d %lld %lld", &u, &a, &b);
        long long l1 = (a + prevAns) % A;
        long long l2 = (b + prevAns) % A;
        long long L = min(l1, l2), R = max(l1, l2);
        long long ans = 0;
        int Lv = (int)L, Rv = (int)R;
        int cur = u;
        int partNode = 0;
        int idx = (int)distUp[u].size() - 1;
        while (cur) {
            int d = distUp[u][idx];
            {
                int lo = cStart[cur] + 1, hi = cStart[cur] + cLen[cur];
                int i0 = lbIdx(poolAge, lo, hi + 1, Lv);
                int i1 = ubIdx(poolAge, lo, hi + 1, Rv);
                if (i1 > i0) ans += (poolPref[i1] - poolPref[i0]) + (long long)(i1 - i0) * d;
            }
            if (partNode) {
                int lo = pStart[partNode] + 1, hi = pStart[partNode] + pLen[partNode];
                int i0 = lbIdx(poolAge, lo, hi + 1, Lv);
                int i1 = ubIdx(poolAge, lo, hi + 1, Rv);
                if (i1 > i0) ans -= (poolPref[i1] - poolPref[i0]) + (long long)(i1 - i0) * d;
            }
            partNode = cur;
            cur = parCd[cur];
            --idx;
        }
        prevAns = ans;
        char buf[24];
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fputs(out.c_str(), stdout);
    return 0;
}
