#include <bits/stdc++.h>
using namespace std;
typedef unsigned char u8;
typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string s;
        cin >> s;
        int n = (int)s.size();
        if (n <= 1) {
            cout << "0 1\n";
            continue;
        }
        // Direct case: for each cut k, LCS(s[0..k-1], s[k..n-1]).
        // Dynamic DP table with difference representation (U: vertical diff, L: horizontal diff).
        int width = n;
        size_t total = (size_t)(n + 1) * width;
        vector<u8> U(total, 0), H(total, 0);
        vector<int> direct(n + 1, 0);
        vector<int> prevRows, nextRows;
        prevRows.reserve(n + 1);
        nextRows.reserve(n + 1);

        for (int p = 0; p <= n - 2; p++) {
            int i = p + 1;
            char c = s[p];
            // Append row i for old B = s[p..n-1] (active slots p..n-1)
            u8 leftU = 0;
            size_t rowBase = (size_t)i * width;
            size_t prevBase = (size_t)(i - 1) * width;
            for (int k = p; k < n; k++) {
                u8 Lup = H[prevBase + k];
                u8 eq = (c == s[k]) ? 1 : 0;
                u8 v = max(max(Lup, leftU), eq);
                u8 nu = (u8)(v - Lup);
                u8 nl = (u8)(v - leftU);
                U[rowBase + k] = nu;
                H[rowBase + k] = nl;
                leftU = nu;
            }
            // Delete first character of B. New active slots are p+1..n-1,
            // aligned with old columns whose slots are unchanged.
            prevRows.clear();
            for (int r = 1; r <= i; r++) {
                if (U[(size_t)r * width + p] != 0) prevRows.push_back(r);
            }
            for (int k = p + 1; k < n && !prevRows.empty(); k++) {
                nextRows.clear();
                size_t plen = prevRows.size();
                size_t pi = 0;
                int aboveRow = -1;
                bool anyU = false;
                while (pi < plen || aboveRow != -1) {
                    int r;
                    if (aboveRow != -1 && (pi >= plen || aboveRow <= prevRows[pi])) {
                        r = aboveRow;
                        aboveRow = -1;
                        if (pi < plen && prevRows[pi] == r) pi++;
                    } else {
                        r = prevRows[pi++];
                    }
                    size_t base = (size_t)r * width;
                    u8 oldU = U[base + k];
                    u8 oldH = H[base + k];
                    u8 Lup = H[(size_t)(r - 1) * width + k];
                    u8 Uleft = (k == p + 1) ? 0 : U[base + k - 1];
                    u8 eq = (s[r - 1] == s[k]) ? 1 : 0;
                    u8 v = max(max(Lup, Uleft), eq);
                    u8 nu = (u8)(v - Lup);
                    u8 nh = (u8)(v - Uleft);
                    U[base + k] = nu;
                    H[base + k] = nh;
                    if (nu != oldU) {
                        nextRows.push_back(r);
                        anyU = true;
                    }
                    if (nh != oldH && r < i) {
                        aboveRow = r + 1;
                    }
                }
                prevRows.swap(nextRows);
                if (!anyU) break;
            }
            int val = 0;
            int last = n - 1;
            for (int r = 1; r <= i; r++) val += U[(size_t)r * width + last];
            direct[p + 1] = val;
        }

        // Rotated case: for cut k, LCS(s[0..k-1], reverse(s[k..n-1]))
        // = LCS(prefix of s length k, prefix of rev(s) length n-k).
        string rev(s.rbegin(), s.rend());
        int W = (n + 63) >> 6;
        vector<vector<ull> > mask(26, vector<ull>(W, 0));
        for (int j = 0; j < n; j++) {
            int c = rev[j] - 'a';
            mask[c][j >> 6] |= 1ULL << (j & 63);
        }
        vector<ull> S(W, 0);
        vector<int> rot(n + 1, 0);
        int bestLen = 0, bestPos = 1;
        // process prefix length k of s
        for (int k = 1; k <= n - 1; k++) {
            int c = s[k - 1] - 'a';
            const vector<ull> &mc = mask[c];
            ull prevHigh = 0, borrow = 0;
            for (int w = 0; w < W; w++) {
                ull sw = S[w];
                ull y = (sw << 1) | prevHigh | (w == 0 ? 1ULL : 0ULL);
                prevHigh = sw >> 63;
                ull x = sw | mc[w];
                ull t = x - y;
                ull b1 = (x < y) ? 1ULL : 0ULL;
                ull d = t - borrow;
                ull b2 = (t < borrow) ? 1ULL : 0ULL;
                borrow = b1 | b2;
                S[w] = x & ~d;
            }
            int l = n - k;
            int full = l >> 6, rem = l & 63;
            int cnt = 0;
            for (int w = 0; w < full; w++) cnt += __builtin_popcountll(S[w]);
            if (rem) cnt += __builtin_popcountll(S[full] & ((1ULL << rem) - 1ULL));
            rot[k] = cnt;
            int len = max(direct[k], rot[k]);
            if (len > bestLen) {
                bestLen = len;
                bestPos = k;
            }
        }
        cout << (2 * bestLen) << ' ' << bestPos << '\n';
    }
    return 0;
}
