#include <bits/stdc++.h>
using namespace std;

/* Ice & Fire warriors.  For a temperature T let
     P(T) = total energy of ice warriors with x <= T   (non-decreasing)
     Q(T) = total energy of fire warriors with x >= T  (non-increasing)
   The energy burnt is 2*min(P,Q).  The maximum of min(P,Q) is attained at the
   crossing of P and Q, and every value only changes at a warrior coordinate,
   so only compressed coordinates are checked.
   Fenwick trees: delta (step increments of P(k)+Q_before(k)), ice, fire. */

static const int MAXQ = 2000005;

int Qn;
static int isIns[MAXQ];
static int wt[MAXQ];       /* 0 = ice, 1 = fire  */
static int wx[MAXQ];       /* raw coordinate     */
static int wy[MAXQ];       /* energy             */
static int wxi[MAXQ];      /* compressed index   */
static char alive[MAXQ];
static int cntAt[2][MAXQ];

int m;                     /* number of distinct coordinates */
static long long fdelta[MAXQ], fice[MAXQ], ffir[MAXQ];
int LOGN;

static inline void bitAdd(long long* t, int i, long long v) {
    for (; i <= m; i += i & -i) t[i] += v;
}
static inline long long bitSum(long long* t, int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}
/* largest k with prefix(k) <= T (0 if prefix(1) > T) */
static int bitLast(long long* t, long long T) {
    int k = 0;
    long long sum = 0;
    for (int pw = LOGN; pw; pw >>= 1) {
        if (k + pw <= m && sum + t[k + pw] <= T) {
            k += pw;
            sum += t[k];
        }
    }
    return k;
}

/* 输出最多 q=2e6 行、每行 "x energy\n"（x<2^31 十位数 + 能量十位数）≈ 44 MB，
   而这里原本只开 1<<25 = 33.5 MB ⇒ 越界写坏其它静态数组、末尾输出被截断。
   实测：官方第 10 个点标准输出 39.4 MB，旧代码只产出 38.8 MB ⇒ WA 90。
   现在改成分块冲刷：快满就先写出去再从头用。 */
static const int OUTCHUNK = 1 << 24;          /* 16 MB 一片 */
static char outbuf[OUTCHUNK];
static int outPos;
static inline void flushOut() {
    if (outPos) { fwrite(outbuf, 1, outPos, stdout); outPos = 0; }
}
static inline void outCh(char c) {
    if (outPos >= OUTCHUNK) flushOut();
    outbuf[outPos++] = c;
}
static inline void outNum(long long x) {
    char tmp[24];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    while (x) { tmp[n++] = char('0' + x % 10); x /= 10; }
    while (n) outCh(tmp[--n]);
}

int main() {
    int q;
    if (scanf("%d", &q) != 1) return 0;
    Qn = q;
    vector<int> xs;
    xs.reserve(q);
    for (int i = 1; i <= q; ++i) {
        int tp;
        scanf("%d", &tp);
        if (tp == 1) {
            int t, x, y;
            scanf("%d %d %d", &t, &x, &y);
            isIns[i] = 1; wt[i] = t; wx[i] = x; wy[i] = y;
            xs.push_back(x);
        } else {
            int k;
            scanf("%d", &k);
            isIns[i] = 0; wxi[i] = k;   /* store the referenced line here */
        }
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    m = (int)xs.size();
    for (int i = 1; i <= q; ++i) if (isIns[i]) {
        wxi[i] = (int)(lower_bound(xs.begin(), xs.end(), wx[i]) - xs.begin()) + 1;
        alive[i] = 1;
    }
    LOGN = 1;
    while ((LOGN << 1) <= m) LOGN <<= 1;

    set<int> iceIdx, fireIdx;
    long long totalFire = 0, totalIce = 0;

    for (int i = 1; i <= q; ++i) {
        if (isIns[i]) {
            int j = wxi[i], y = wy[i];
            if (wt[i] == 0) {
                bitAdd(fice, j, y);
                bitAdd(fdelta, j, y);
                ++cntAt[0][j];
                iceIdx.insert(j);
                totalIce += y;
            } else {
                bitAdd(ffir, j, y);
                if (j + 1 <= m) bitAdd(fdelta, j + 1, y);
                ++cntAt[1][j];
                fireIdx.insert(j);
                totalFire += y;
            }
        } else {
            int k = wxi[i];
            alive[k] = 0;
            int j = wxi[k], y = wy[k];
            if (wt[k] == 0) {
                bitAdd(fice, j, -y);
                bitAdd(fdelta, j, -y);
                if (--cntAt[0][j] == 0) iceIdx.erase(j);
                totalIce -= y;
            } else {
                bitAdd(ffir, j, -y);
                if (j + 1 <= m) bitAdd(fdelta, j + 1, -y);
                if (--cntAt[1][j] == 0) fireIdx.erase(j);
                totalFire -= y;
            }
        }
        if (iceIdx.empty() || fireIdx.empty() || *iceIdx.begin() > *fireIdx.rbegin()) {
            outCh('P'); outCh('e'); outCh('a'); outCh('c'); outCh('e'); outCh('\n');
            continue;
        }
        /* crossing point */
        int kstar = bitLast(fdelta, totalFire);
        long long t0;
        if (kstar >= m) {
            t0 = bitSum(fice, m);
        } else if (kstar == 0) {
            t0 = bitSum(ffir, m);   /* Q(1) = totalFire */
        } else {
            long long p = bitSum(fice, kstar);
            long long q = totalFire - bitSum(ffir, kstar);   /* Q(kstar+1) */
            t0 = p > q ? p : q;
        }
        if (t0 <= 0) {
            outCh('P'); outCh('e'); outCh('a'); outCh('c'); outCh('e'); outCh('\n');
            continue;
        }
        /* largest k with Q(k) >= t0 : prefFire(k-1) <= totalFire - t0 */
        int j = bitLast(ffir, totalFire - t0);
        int b = j + 1;
        if (b > m) b = m;
        outNum(xs[b - 1]);
        outCh(' ');
        outNum(2 * t0);
        outCh('\n');
    }
    flushOut();
    return 0;
}
