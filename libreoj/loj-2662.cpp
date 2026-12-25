#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    // Only blocks with a[i] <= i+1 can EVER be at the correct height, because
    // after deletions block i is at height at most i+1. Blocks with a[i] > i+1
    // are excluded only from the chain-DP candidates; they are still kept as
    // ordinary filler blocks by the construction below.
    // Chain condition for correct blocks: a strictly increasing and
    // b = (i+1)-a[i] nondecreasing (height differences <= index differences).
    vector<int> order;
    order.reserve(n);
    for (int i = 0; i < n; i++) if (a[i] <= i + 1) order.push_back(i);
    sort(order.begin(), order.end(), [&](int x, int y) {
        if (a[x] != a[y]) return a[x] < a[y];
        return x < y;
    });
    int M = n + 1;
    vector<int> bitLen(M + 1, 0), bitIdx(M + 1, -1);
    auto query = [&](int pos) {
        pair<int,int> best = {0, -1};
        while (pos > 0) {
            if (bitLen[pos] > best.first) best = {bitLen[pos], bitIdx[pos]};
            pos -= pos & -pos;
        }
        return best;
    };
    auto update = [&](int pos, int len, int idx) {
        while (pos <= M) {
            if (len > bitLen[pos]) { bitLen[pos] = len; bitIdx[pos] = idx; }
            pos += pos & -pos;
        }
    };
    vector<int> dp(n, 0), par(n, -1);
    int bestLen = 0, bestIdx = -1;
    int p = (int)order.size();
    for (int s = 0; s < p; ) {
        int e = s;
        while (e < p && a[order[e]] == a[order[s]]) e++;
        // Query all first so equal a values cannot chain to each other.
        for (int t = s; t < e; t++) {
            int i = order[t];
            int b = (i + 1) - a[i];
            pair<int,int> res = query(b + 1);
            dp[i] = res.first + 1;
            par[i] = res.second;
            if (dp[i] > bestLen) { bestLen = dp[i]; bestIdx = i; }
        }
        for (int t = s; t < e; t++) {
            int i = order[t];
            int b = (i + 1) - a[i];
            update(b + 1, dp[i], i);
        }
        s = e;
    }
    vector<int> sel;
    for (int x = bestIdx; x != -1; x = par[x]) sel.push_back(x);
    reverse(sel.begin(), sel.end());
    // Construction: prevIdx is the last selected correct block, prevH its
    // height. Before the next correct block idx (height h), exactly
    // need = h-prevH-1 blocks of the gap must be kept. The DP chain property
    // guarantees 0 <= need <= gap size. Keep the first `need` gap blocks and
    // remove the rest of the gap; then idx lands exactly at height h.
    // Blocks above the last selected correct block are all kept unchanged.
    // Blocks with a[j] > j+1 can never become correct at any height <= j+1.
    vector<int> removed;
    int prevIdx = -1, prevH = 0;
    for (int idx : sel) {
        int h = a[idx];
        int gapStart = prevIdx + 1;
        int gapLen = idx - gapStart;        // number of blocks strictly between
        int need = h - prevH - 1;           // filler blocks to keep in this gap
        assert(need >= 0 && need <= gapLen); // guaranteed by the DP chain, also verified by brute tests
        // Keep the FIRST `need` blocks of the gap; remove the remaining ones.
        for (int j = gapStart + need; j < idx; j++) removed.push_back(j + 1);
        prevIdx = idx;
        prevH = h;
    }
    // All blocks above the last selected correct block are kept unchanged.
    printf("%d\n", (int)removed.size());
    for (int i = 0; i < (int)removed.size(); i++) {
        if (i) putchar(' ');
        printf("%d", removed[i]);
    }
    putchar('\n');
    return 0;
}
