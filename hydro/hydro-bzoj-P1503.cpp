#include <bits/stdc++.h>
using namespace std;

// NOI2004 郁闷的出纳员: salaries shifted by delta; Fenwick over stored values.
const int MAXV = 800005;
const int OFFSET = 300005;
static int bit[MAXV], freq[MAXV];
static int delta = 0, cur_cnt = 0, left_cnt = 0;

static void add(int i, int v) { for (; i < MAXV; i += i & -i) bit[i] += v; }
static int kth(int k) {
    int idx = 0;
    int pw = 1;
    while ((pw << 1) < MAXV) pw <<= 1;
    for (int d = pw; d; d >>= 1) {
        int nx = idx + d;
        if (nx < MAXV && bit[nx] < k) { idx = nx; k -= bit[nx]; }
    }
    return idx + 1;
}

int main() {
    int n, minw;
    if (scanf("%d %d", &n, &minw) != 2) return 0;
    char op;
    int k;
    for (int i = 0; i < n; ++i) {
        scanf(" %c %d", &op, &k);
        if (op == 'I') {
            if (k >= minw) {
                int val = k - delta;
                int idx = val + OFFSET;
                if (idx >= 1 && idx < MAXV) { add(idx, 1); freq[idx]++; cur_cnt++; }
            }
        } else if (op == 'A') {
            delta += k;
        } else if (op == 'S') {
            delta -= k;
            int threshold = minw - delta; // stored value must be >= threshold
            long long tidx = (long long)threshold + OFFSET; // remove idx < tidx
            while (cur_cnt > 0) {
                int idx = kth(1);
                if ((long long)idx >= tidx) break;
                int c = freq[idx];
                add(idx, -c);
                freq[idx] = 0;
                cur_cnt -= c;
                left_cnt += c;
            }
        } else if (op == 'F') {
            if (k > cur_cnt) printf("-1\n");
            else {
                int idx = kth(cur_cnt - k + 1);
                printf("%d\n", idx - OFFSET + delta);
            }
        }
    }
    printf("%d\n", left_cnt);
    return 0;
}
