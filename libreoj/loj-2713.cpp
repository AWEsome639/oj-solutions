#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

// P = 1: decide whether a bracket string is RGB-readable and, if so,
// construct a coloring.  Scanning from left to right we maintain the
// minimum and maximum possible prefix balance after each bracket when every
// '(' contributes +1 or +2 and every ')' contributes -1 or -2 to a scalar
// walk that must stay >= 0 and finish at 0.  The two alternatives correspond
// to coloring the bracket red/blue (+1/-1) or green (+2/-2).
int checkReadable(const string &s) {
    int low = 0, high = 0;
    for (char ch : s) {
        if (ch == '(') {
            low += 1;
            high += 2;
        } else {
            low -= 2;
            high -= 1;
            if (low < 0) low = 0;
            if (high < 0) return -1;
        }
    }
    if (low > 0) return -1;
    return high;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int P, T;
    if (!(cin >> P >> T)) return 0;

    if (P == 1) {
        while (T--) {
            string s;
            cin >> s;
            int n = (int)s.size();
            int res = checkReadable(s);
            if (res == -1) {
                cout << "impossible\n";
                continue;
            }
            // code: 1 -> R, -1 -> B, 0 or 2 -> G (2 marks a forced green)
            vector<int> color(n, 0);
            int alternating = -1;
            if (res > 0) {
                // From the right, allocate the excess green contributions
                // (walking backwards until res contributions are fixed).
                for (int i = n - 1; i >= 0 && res > 0; --i) {
                    if (s[i] == '(') {
                        color[i] = alternating;
                        alternating = -alternating;
                    } else {
                        color[i] = 2;
                    }
                    --res;
                }
            }
            alternating = -1;
            for (int i = 0; i < n; ++i) {
                if (s[i] != ')') continue;
                if (color[i] == 2) break;
                color[i] = alternating;
                alternating = -alternating;
            }
            for (int i = 0; i < n; ++i) {
                if (color[i] == 1) cout << 'R';
                else if (color[i] == -1) cout << 'B';
                else cout << 'G';
            }
            cout << '\n';
        }
        return 0;
    }

    // P = 2: read all queries, precompute answers up to the maximum N.
    vector<int> queries(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        cin >> queries[i];
        maxN = max(maxN, queries[i]);
    }
    vector<int> ans(maxN + 1, 0);
    if (maxN > 0) {
        const int K = 2 * maxN + 2;
        vector<vector<int> > cur(maxN + 2, vector<int>(K, 0));
        vector<vector<int> > nxt(maxN + 2, vector<int>(K, 0));
        cur[0][0] = 1;
        for (int i = 0; i < maxN; ++i) {
            for (int j = 0; j <= i + 1; ++j)
                fill(nxt[j].begin(), nxt[j].end(), 0);
            for (int j = 0; j <= i; ++j) {
                for (int k = 0; k <= 2 * i; ++k) {
                    int v = cur[j][k];
                    if (!v) continue;
                    // '(' step: (j,k) -> (j+1,k+2)
                    int &a = nxt[j + 1][k + 2];
                    a += v;
                    if (a >= MOD) a -= MOD;
                    // ')' step (only if current scalar balance allows it)
                    if (k > 0) {
                        int &b = nxt[max(0, j - 2)][k - 1];
                        b += v;
                        if (b >= MOD) b -= MOD;
                    }
                }
            }
            // Number of readable strings of length i+1 = states with j=0.
            long long sum = 0;
            for (int k = 0; k <= 2 * i; ++k) {
                sum += nxt[0][k];
                if (sum >= (long long)MOD * MOD) sum %= MOD;
            }
            ans[i + 1] = (int)(sum % MOD);
            cur.swap(nxt);
        }
    }
    for (int q : queries) cout << ans[q] << '\n';
    return 0;
}
