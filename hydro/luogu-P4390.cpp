#include <bits/stdc++.h>

using namespace std;

/* Mokia: offline CDQ divide and conquer over time.
 * Each rectangle query is split into four prefix queries.
 * An event list is built in input order; CDQ splits it by time,
 * then left-half updates are counted into right-half queries
 * using a Fenwick tree indexed by compressed y. */

static const int MAXE = 200005;
static const int MAXQ = 10005;

struct Event {
    int type;   /* 0 = update, 1 = query prefix */
    int x;
    int y;
    int val;    /* update: added users; query: sign +1 / -1 */
    int id;     /* query index */
};

static Event ev[MAXE];
static Event buf[MAXE];
static int ys[MAXE];
static long long tree[MAXE];
static long long ans[MAXQ];
static int nEvents = 0;
static int mY = 0;

/* fast input */
static char inBuf[1 << 24];
static int inLen = 0, inPos = 0;

static int readInt(void) {
    while (inPos < inLen && (inBuf[inPos] < '-' || inBuf[inPos] > '9')) ++inPos;
    int sign = 1;
    if (inPos < inLen && inBuf[inPos] == '-') { sign = -1; ++inPos; }
    int v = 0;
    while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') {
        v = v * 10 + (inBuf[inPos] - '0');
        ++inPos;
    }
    return v * sign;
}

static void bitAdd(int pos, long long v) {
    for (; pos <= mY; pos += pos & (-pos)) tree[pos] += v;
}

static long long bitSum(int pos) {
    long long s = 0;
    for (; pos > 0; pos -= pos & (-pos)) s += tree[pos];
    return s;
}

static void pushEvent(int type, int x, int y, int val, int id) {
    ev[nEvents].type = type;
    ev[nEvents].x = x;
    ev[nEvents].y = y;
    ev[nEvents].val = val;
    ev[nEvents].id = id;
    ++nEvents;
}

static void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);

    int i = l, j = mid + 1, k = l;
    while (j <= r) {
        while (i <= mid && ev[i].x <= ev[j].x) {
            if (ev[i].type == 0) bitAdd(ev[i].y, ev[i].val);
            buf[k++] = ev[i++];
        }
        if (ev[j].type == 1) ans[ev[j].id] += (long long)ev[j].val * bitSum(ev[j].y);
        buf[k++] = ev[j++];
    }
    int stop = i;
    while (i <= mid) buf[k++] = ev[i++];

    for (int t = l; t < stop; ++t)
        if (ev[t].type == 0) bitAdd(ev[t].y, -ev[t].val);
    for (int t = l; t <= r; ++t) ev[t] = buf[t];
}

int main(void) {
    for (;;) {
        int got = (int)fread(inBuf + inLen, 1, sizeof(inBuf) - inLen, stdin);
        if (got <= 0) break;
        inLen += got;
        if (inLen == (int)sizeof(inBuf)) break;
    }

    int op = readInt();
    if (op == 0) readInt();   /* w, not needed */

    int qCount = 0;
    for (;;) {
        op = readInt();
        if (op == 1) {
            int x = readInt();
            int y = readInt();
            int a = readInt();
            pushEvent(0, x, y, a, -1);
        } else if (op == 2) {
            int x1 = readInt();
            int y1 = readInt();
            int x2 = readInt();
            int y2 = readInt();
            int id = qCount++;
            /* prefix(x2, y2) - prefix(x1-1, y2) - prefix(x2, y1-1) + prefix(x1-1, y1-1) */
            if (x2 > 0 && y2 > 0) pushEvent(1, x2, y2, 1, id);
            if (x1 - 1 > 0 && y2 > 0) pushEvent(1, x1 - 1, y2, -1, id);
            if (x2 > 0 && y1 - 1 > 0) pushEvent(1, x2, y1 - 1, -1, id);
            if (x1 - 1 > 0 && y1 - 1 > 0) pushEvent(1, x1 - 1, y1 - 1, 1, id);
        } else {
            break;
        }
    }

    /* compress y coordinates */
    for (int i = 0; i < nEvents; ++i) ys[i] = ev[i].y;
    sort(ys, ys + nEvents);
    mY = (int)(unique(ys, ys + nEvents) - ys);
    for (int i = 0; i < nEvents; ++i)
        ev[i].y = (int)(lower_bound(ys, ys + mY, ev[i].y) - ys) + 1;

    if (nEvents > 0) cdq(0, nEvents - 1);

    for (int id = 0; id < qCount; ++id) printf("%lld\n", ans[id]);
    return 0;
}
