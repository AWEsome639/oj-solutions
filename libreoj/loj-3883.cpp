#include <bits/stdc++.h>
using namespace std;

struct PairHash {
    size_t operator()(unsigned long long x) const {
        x ^= x >> 33;
        x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33;
        x *= 0xc4ceb9fe1a85ec53ULL;
        x ^= x >> 33;
        return (size_t)x;
    }
};

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
        vector<int> odd(n + 1, 0), even(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            if (i & 1) odd[a[i]]++;
            else even[a[i]]++;
        }
        unordered_map<unsigned long long, int, PairHash> pen;
        pen.reserve(4 * n + 10);
        pen.max_load_factor(0.7f);
        /* enumerate maximal 2-periodic segments of length >= 2 */
        int l = 1;
        while (l <= n - 1) {
            if (l > 1 && (l + 1 <= n) && a[l - 1] == a[l + 1]) { l++; continue; }
            int r = l + 1;
            while (r + 1 <= n && a[r - 1] == a[r + 1]) r++;
            int len = r - l + 1;
            int c, d;
            /* 1-indexed parity: odd indices hold d (wrong parity), even indices hold c */
            if (l & 1) { d = a[l]; c = a[l + 1]; }
            else { c = a[l]; d = a[l + 1]; }
            unsigned long long key = ((unsigned long long)(unsigned)c << 32) | (unsigned)d;
            pen[key] += len / 2;
            l++;
        }
        vector<int> vals(n);
        for (int i = 0; i < n; i++) vals[i] = i + 1;
        sort(vals.begin(), vals.end(), [&even](int x, int y) {
            if (even[x] != even[y]) return even[x] > even[y];
            return x < y;
        });
        int best = 0;
        for (int c = 1; c <= n; c++) {
            for (size_t k = 0; k < vals.size(); k++) {
                int d = vals[k];
                if (d == c) continue;
                unsigned long long key = ((unsigned long long)(unsigned)c << 32) | (unsigned)d;
                unordered_map<unsigned long long, int, PairHash>::iterator it = pen.find(key);
                int p = (it == pen.end()) ? 0 : it->second;
                int score = odd[c] + even[d] - p;
                if (score > best) best = score;
                if (p == 0) break;
            }
        }
        printf("%d\n", n - best);
    }
    return 0;
}
