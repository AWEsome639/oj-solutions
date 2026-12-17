#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> k;
vector<int> cnt, nxt;
int B, nb;

// Rebuild the block that contains position i (1-indexed).
void build(int b) {
    int l = b * B + 1;
    int r = min(n, (b + 1) * B);
    for (int i = r; i >= l; --i) {
        int j = i + k[i];
        if (j > r) {
            // One step leaves this block (or the whole array).
            cnt[i] = 1;
            nxt[i] = j;
        } else {
            // Jump inside the block: reuse the answer of j.
            cnt[i] = cnt[j] + 1;
            nxt[i] = nxt[j];
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    k.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%d", &k[i]);

    B = (int)sqrt((double)n) + 1;
    nb = (n + B - 1) / B;
    cnt.assign(n + 1, 0);
    nxt.assign(n + 1, 0);
    for (int b = 0; b < nb; ++b) build(b);

    if (scanf("%d", &m) != 1) return 0;
    while (m--) {
        int op, j;
        scanf("%d %d", &op, &j);
        ++j; // input uses 0-based device indices
        if (op == 1) {
            int ans = 0;
            int cur = j;
            // Hop block by block; each hop is one O(1) record.
            while (cur <= n) {
                ans += cnt[cur];
                cur = nxt[cur];
            }
            printf("%d\n", ans);
        } else {
            int val;
            scanf("%d", &val);
            k[j] = val;
            build((j - 1) / B);
        }
    }
    return 0;
}
