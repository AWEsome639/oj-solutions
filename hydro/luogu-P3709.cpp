#include <bits/stdc++.h>

/* P3709: for a query [l, r], the loss of rp equals the maximum frequency of
   any single value inside the interval, so the answer is -maxFrequency.
   Values can be as large as 1e9, therefore compress them first.
   Then answer all offline queries with Mo's algorithm:
     cnt[v]      : how many times compressed value v appears in the window
     freqCnt[k]  : how many distinct values appear exactly k times
     curMax      : largest k with freqCnt[k] > 0
   Complexity: O((n + m) * sqrt(n)) time, O(n) memory. */

using namespace std;

static const int MAXN = 200005;

int n, m;
int a[MAXN];
int solt[MAXN];   /* compressed values */
int uniqVal[MAXN];/* distinct raw values, sorted */
int cnt[MAXN];    /* occurrences of each value in the current window */
int freqCnt[MAXN];/* number of values with a given occurrence count */
int curMax = 0;   /* current maximum occurrence count */
int res[MAXN];    /* answer of every query, stored as -curMax */

struct Query {
    int l, r, id;
} qs[MAXN];

int blkSize;

bool moCmp(const Query &x, const Query &y) {
    int bx = x.l / blkSize;
    int by = y.l / blkSize;
    if (bx != by) return bx < by;
    if (bx & 1) return x.r > y.r;  /* odd-even ordering halves pointer moves */
    return x.r < y.r;
}

static inline void addPos(int pos) {
    int v = solt[pos];
    int c = cnt[v];
    if (c > 0) --freqCnt[c];
    cnt[v] = c + 1;
    ++freqCnt[c + 1];
    if (c + 1 > curMax) curMax = c + 1;
}

static inline void delPos(int pos) {
    int v = solt[pos];
    int c = cnt[v];
    --freqCnt[c];
    cnt[v] = c - 1;
    if (c - 1 > 0) ++freqCnt[c - 1];
    if (freqCnt[curMax] == 0) --curMax;
}

/* simple buffered reader (pure ASCII, avoids iostream overhead) */
static char buf[1 << 16];
static int bufLen = 0, bufPos = 0;

static inline int readInt() {
    int x = 0;
    int sign = 1;
    char c;
    do {
        if (bufPos >= bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) return 0;
        }
        c = buf[bufPos++];
    } while (c <= ' ');
    if (c == '-') {
        sign = -1;
        if (bufPos >= bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
        }
        c = buf[bufPos++];
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (bufPos >= bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) break;
        }
        c = buf[bufPos++];
    }
    return x * sign;
}

int main() {
    n = readInt();
    m = readInt();
    for (int i = 1; i <= n; ++i) {
        a[i] = readInt();
        uniqVal[i] = a[i];
    }

    /* coordinate compression */
    sort(uniqVal + 1, uniqVal + n + 1);
    int uniq = (int)(unique(uniqVal + 1, uniqVal + n + 1) - uniqVal - 1);
    for (int i = 1; i <= n; ++i) {
        solt[i] = (int)(lower_bound(uniqVal + 1, uniqVal + uniq + 1, a[i]) - uniqVal);
    }

    for (int i = 1; i <= m; ++i) {
        qs[i].l = readInt();
        qs[i].r = readInt();
        if (qs[i].l > qs[i].r) swap(qs[i].l, qs[i].r);
        qs[i].id = i;
    }

    blkSize = (int)((double)n / sqrt((double)m + 1.0));
    if (blkSize < 1) blkSize = 1;
    sort(qs + 1, qs + m + 1, moCmp);

    int curL = 1, curR = 0;
    curMax = 0;
    for (int i = 1; i <= m; ++i) {
        int l = qs[i].l, r = qs[i].r;
        while (curR < r) addPos(++curR);
        while (curL > l) addPos(--curL);
        while (curR > r) delPos(curR--);
        while (curL < l) delPos(curL++);
        res[qs[i].id] = -curMax;
    }

    for (int i = 1; i <= m; ++i) {
        printf("%d\n", res[i]);
    }
    return 0;
}
