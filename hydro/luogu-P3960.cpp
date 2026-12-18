#include <bits/stdc++.h>
using namespace std;

struct Query {
    int x, y;
};

struct SegNode {
    int lc, rc, cnt;
};

static const int MAXSEG = 14000005;
static SegNode seg[MAXSEG];
static int segPtr = 1;

int newSegNode(int cnt) {
    int id = segPtr++;
    seg[id].lc = 0;
    seg[id].rc = 0;
    seg[id].cnt = cnt;
    return id;
}

void erasePoint(int &node, int l, int r, int pos) {
    if (node == 0) {
        node = newSegNode(r - l + 1);
    }
    --seg[node].cnt;
    if (l == r) {
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        erasePoint(seg[node].lc, l, mid, pos);
    } else {
        erasePoint(seg[node].rc, mid + 1, r, pos);
    }
}

int kthPoint(int node, int l, int r, int k) {
    if (l == r) {
        return l;
    }
    int mid = (l + r) >> 1;
    int leftCnt;
    if (node == 0 || seg[node].lc == 0) {
        leftCnt = mid - l + 1;
    } else {
        leftCnt = seg[seg[node].lc].cnt;
    }
    if (k <= leftCnt) {
        int lc = (node == 0 ? 0 : seg[node].lc);
        return kthPoint(lc, l, mid, k);
    } else {
        int rc = (node == 0 ? 0 : seg[node].rc);
        return kthPoint(rc, mid + 1, r, k - leftCnt);
    }
}

inline void bitAdd(vector<int> &bit, int base, int n, int idx, int delta) {
    for (int i = idx; i <= n; i += i & -i) {
        bit[base + i] += delta;
    }
}

inline int bitKth(const vector<int> &bit, int base, int n, int k) {
    int idx = 0;
    int step = 1;
    while ((step << 1) <= n) {
        step <<= 1;
    }
    for (; step; step >>= 1) {
        int nxt = idx + step;
        if (nxt <= n && bit[base + nxt] < k) {
            idx = nxt;
            k -= bit[base + nxt];
        }
    }
    return idx + 1;
}

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);

    vector<Query> queries(q);
    vector<int> rowAppendCnt(n + 2, 0);

    for (int i = 0; i < q; ++i) {
        scanf("%d %d", &queries[i].x, &queries[i].y);
        if (queries[i].y < m) {
            ++rowAppendCnt[queries[i].x];
        }
    }

    vector<int> rowOff(n + 2, 0);
    int totalRowSlots = 0;
    for (int x = 1; x <= n; ++x) {
        rowOff[x] = totalRowSlots;
        totalRowSlots += rowAppendCnt[x] + 1;
    }

    vector<int> rowBit(totalRowSlots, 0);
    vector<long long> rowExtraVal(totalRowSlots, 0);

    vector<int> rowNextSlot(n + 2, 0);
    vector<int> rowRemain(n + 2, 0);
    vector<int> rowRoot(n + 2, 0);

    int initialRowLen = (m > 1 ? m - 1 : 0);
    for (int x = 1; x <= n; ++x) {
        rowRemain[x] = initialRowLen;
    }

    int colRoot = 0;
    int colRemain = n;
    vector<long long> colExtraVal(q + 1, 0);
    vector<int> colBit(q + 1, 0);
    int colNextSlot = 0;

    for (int i = 0; i < q; ++i) {
        int x = queries[i].x;
        int y = queries[i].y;
        long long ans;

        if (y == m) {
            if (x <= colRemain) {
                int pos = kthPoint(colRoot, 1, n, x);
                erasePoint(colRoot, 1, n, pos);
                --colRemain;
                ans = (long long)pos * m;
            } else {
                int rank = x - colRemain;
                int slot = bitKth(colBit, 0, q, rank);
                ans = colExtraVal[slot];
                bitAdd(colBit, 0, q, slot, -1);
            }

            ++colNextSlot;
            colExtraVal[colNextSlot] = ans;
            bitAdd(colBit, 0, q, colNextSlot, 1);

            printf("%lld\n", ans);
        } else {
            if (y <= rowRemain[x]) {
                int pos = kthPoint(rowRoot[x], 1, initialRowLen, y);
                erasePoint(rowRoot[x], 1, initialRowLen, pos);
                --rowRemain[x];
                ans = (long long)(x - 1) * m + pos;
            } else {
                int rank = y - rowRemain[x];
                int slot = bitKth(rowBit, rowOff[x], rowAppendCnt[x], rank);
                ans = rowExtraVal[rowOff[x] + slot];
                bitAdd(rowBit, rowOff[x], rowAppendCnt[x], slot, -1);
            }

            long long colValue;
            if (x <= colRemain) {
                int pos = kthPoint(colRoot, 1, n, x);
                erasePoint(colRoot, 1, n, pos);
                --colRemain;
                colValue = (long long)pos * m;
            } else {
                int rank = x - colRemain;
                int slot = bitKth(colBit, 0, q, rank);
                colValue = colExtraVal[slot];
                bitAdd(colBit, 0, q, slot, -1);
            }

            ++rowNextSlot[x];
            int rowSlot = rowNextSlot[x];
            rowExtraVal[rowOff[x] + rowSlot] = colValue;
            bitAdd(rowBit, rowOff[x], rowAppendCnt[x], rowSlot, 1);

            ++colNextSlot;
            colExtraVal[colNextSlot] = ans;
            bitAdd(colBit, 0, q, colNextSlot, 1);

            printf("%lld\n", ans);
        }
    }

    return 0;
}
