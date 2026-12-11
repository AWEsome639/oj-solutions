// BZOJ P1396 "Identifying Substrings"
// For each position i, find the minimum length of a substring that contains i
// and occurs exactly once in S.
// Method: suffix automaton + two range-chmin / point-query segment trees.
#include <cstdio>
#include <cstring>

static const int MAXN = 500000 + 5;
static const int MAXS = 2 * MAXN;
static const int SIG = 26;
static const int INF = 1000000000;

int n;
char s[MAXN];
int stLen[MAXS], stLink[MAXS], stNext[MAXS][SIG];
int stCnt[MAXS], stPos[MAXS];
int orderArr[MAXS], bucket[MAXN];
int tagA[MAXN << 2], tagB[MAXN << 2];
int sz, last;

// Map a byte to a transition index.  The judge data is lower case letters;
// other bytes are folded into the last slot so that we never index out of range.
static inline int charId(unsigned char c) {
    if (c >= 'a' && c <= 'z') return c - 'a';
    return SIG - 1;
}

static void samInit() {
    sz = 1;
    last = 0;
    stLen[0] = 0;
    stLink[0] = -1;
    stCnt[0] = 0;
    stPos[0] = 0;
    memset(stNext[0], 0, sizeof(stNext[0]));
}

static void samExtend(int c, int endPos) {
    int cur = sz++;
    stLen[cur] = stLen[last] + 1;
    stLink[cur] = 0;
    stCnt[cur] = 1;
    stPos[cur] = endPos;
    memset(stNext[cur], 0, sizeof(stNext[cur]));
    int p = last;
    while (p != -1 && stNext[p][c] == 0) {
        stNext[p][c] = cur;
        p = stLink[p];
    }
    if (p == -1) {
        stLink[cur] = 0;
    } else {
        int q = stNext[p][c];
        if (stLen[p] + 1 == stLen[q]) {
            stLink[cur] = q;
        } else {
            int clone = sz++;
            stLen[clone] = stLen[p] + 1;
            stLink[clone] = stLink[q];
            stCnt[clone] = 0;
            stPos[clone] = stPos[q];
            memcpy(stNext[clone], stNext[q], sizeof(stNext[q]));
            while (p != -1 && stNext[p][c] == q) {
                stNext[p][c] = clone;
                p = stLink[p];
            }
            stLink[q] = clone;
            stLink[cur] = clone;
        }
    }
    last = cur;
}

static void rangeChmin(int *tag, int node, int l, int r, int ql, int qr, int val) {
    if (ql <= l && r <= qr) {
        if (val < tag[node]) tag[node] = val;
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeChmin(tag, node << 1, l, mid, ql, qr, val);
    if (qr > mid) rangeChmin(tag, node << 1 | 1, mid + 1, r, ql, qr, val);
}

static int pointQuery(int *tag, int node, int l, int r, int p) {
    int res = tag[node];
    if (l == r) return res;
    int mid = (l + r) >> 1;
    int sub = (p <= mid) ? pointQuery(tag, node << 1, l, mid, p)
                         : pointQuery(tag, node << 1 | 1, mid + 1, r, p);
    return sub < res ? sub : res;
}

int main() {
    if (scanf("%s", s + 1) != 1) return 0;
    n = (int)strlen(s + 1);
    samInit();
    for (int i = 1; i <= n; ++i) samExtend(charId((unsigned char)s[i]), i);

    // Counting sort the states by length so that occurrences can be pushed
    // from longer states to their suffix links.
    for (int i = 0; i <= n; ++i) bucket[i] = 0;
    for (int v = 0; v < sz; ++v) ++bucket[stLen[v]];
    for (int i = 1; i <= n; ++i) bucket[i] += bucket[i - 1];
    for (int v = sz - 1; v >= 0; --v) orderArr[--bucket[stLen[v]]] = v;
    for (int i = sz - 1; i >= 1; --i) {
        int v = orderArr[i];
        stCnt[stLink[v]] += stCnt[v];
    }

    for (int i = 0; i < (n << 2) + 4; ++i) {
        tagA[i] = INF;
        tagB[i] = INF;
    }

    for (int v = 1; v < sz; ++v) {
        if (stCnt[v] != 1) continue;
        // Substrings of this state have lengths [lo, hi] and all end at e.
        int e = stPos[v];
        int lo = stLen[stLink[v]] + 1;
        int hi = stLen[v];

        // For x in [e-hi+1, e-lo] the minimal covering length is e-x+1,
        // stored as (answer[x] + x) chmin (e+1) in tagA.
        int l1 = e - hi + 1;
        if (l1 < 1) l1 = 1;
        int r1 = e - lo;
        if (l1 <= r1) rangeChmin(tagA, 1, 1, n, l1, r1, e + 1);

        // For x in [e-lo+1, e] the minimal covering length is lo.
        int l2 = e - lo + 1;
        if (l2 < 1) l2 = 1;
        if (l2 <= e) rangeChmin(tagB, 1, 1, n, l2, e, lo);
    }

    for (int x = 1; x <= n; ++x) {
        int a = pointQuery(tagA, 1, 1, n, x) - x;
        int b = pointQuery(tagB, 1, 1, n, x);
        int ans = a < b ? a : b;
        printf("%d\n", ans);
    }
    return 0;
}
