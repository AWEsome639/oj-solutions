#include <bits/stdc++.h>
using namespace std;

static const int NEG = -1000000;

// Combine prefix/suffix staircases.
// P[j] = max B-count in prefix with A-count >= j
// Q[j] = max B-count in suffix with A-count >= j
// maximize min(a1 + addFirst + a2, b1 + addSecond + b2)
static int combine(const vector<int>& P, const vector<int>& Q, int n,
                   int addFirst, int addSecond) {
    int jmax = -1;
    for (int k = n; k >= 0; k--) {
        if (Q[k] > NEG / 2) { jmax = k; break; }
    }
    if (jmax < 0) return NEG;
    int res = NEG;
    int jp = jmax;
    for (int j = 0; j <= n; j++) {
        if (P[j] <= NEG / 2) break;   // P is non-increasing
        while (jp > 0 && P[j] + addSecond + Q[jp] < j + addFirst + jp) jp--;
        for (int k = jp; k <= jp + 1 && k <= jmax; k++) {
            if (k < 0 || Q[k] <= NEG / 2) continue;
            int v = min(j + addFirst + k, P[j] + addSecond + Q[k]);
            if (v > res) res = v;
        }
    }
    return res;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<long long> S(n), E(n), xs;
    xs.reserve(2 * n);
    for (int i = 0; i < n; i++) {
        long long s, t;
        if (scanf("%lld %lld", &s, &t) != 2) return 0;
        S[i] = s;
        E[i] = s + t;
        xs.push_back(S[i]);
        xs.push_back(E[i]);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = (int)xs.size();

    vector<int> ls(n), le(n);
    for (int i = 0; i < n; i++) {
        ls[i] = (int)(lower_bound(xs.begin(), xs.end(), S[i]) - xs.begin());
        le[i] = (int)(lower_bound(xs.begin(), xs.end(), E[i]) - xs.begin());
    }

    // cnt[l][r] = number of intervals fully contained in [xs[l], xs[r]]
    vector<vector<int>> cnt(m, vector<int>(m, 0));
    {
        vector<vector<int>> at(m, vector<int>(m, 0));
        for (int i = 0; i < n; i++) at[ls[i]][le[i]]++;
        vector<vector<int>> ps(m, vector<int>(m + 1, 0));
        for (int l = 0; l < m; l++)
            for (int r = 0; r < m; r++) ps[l][r + 1] = ps[l][r] + at[l][r];
        for (int l = m - 1; l >= 0; l--)
            for (int r = 0; r < m; r++)
                cnt[l][r] = ps[l][r + 1] + (l + 1 < m ? cnt[l + 1][r] : 0);
    }

    // prefix dp: dpf[l][a] = max count of hall B, segments partition [0, xs[l]]
    vector<vector<int>> dpf(m, vector<int>(n + 1, NEG));
    dpf[0][0] = 0;
    for (int r = 1; r < m; r++) {
        for (int l = 0; l < r; l++) {
            int c = cnt[l][r];
            for (int a = 0; a <= n; a++) {
                int b = dpf[l][a];
                if (b < 0) continue;
                if (a + c <= n && b > dpf[r][a + c]) dpf[r][a + c] = b;
                if (b + c <= n && b + c > dpf[r][a]) dpf[r][a] = b + c;
            }
        }
    }

    // suffix dp: sd[r][a] = max count of hall B, segments partition [xs[r], xs[m-1]]
    vector<vector<int>> sd(m, vector<int>(n + 1, NEG));
    sd[m - 1][0] = 0;
    for (int l = m - 2; l >= 0; l--) {
        for (int r = l + 1; r < m; r++) {
            int c = cnt[l][r];
            for (int a = 0; a <= n; a++) {
                int b = sd[r][a];
                if (b < 0) continue;
                if (a + c <= n && b > sd[l][a + c]) sd[l][a + c] = b;
                if (b + c <= n && b + c > sd[l][a]) sd[l][a] = b + c;
            }
        }
    }

    // at-least form arrays
    vector<vector<int>> pre(m, vector<int>(n + 1, NEG));
    vector<vector<int>> suf(m, vector<int>(n + 1, NEG));
    for (int l = 0; l < m; l++) {
        int best = NEG;
        for (int j = n; j >= 0; j--) {
            if (dpf[l][j] > best) best = dpf[l][j];
            pre[l][j] = best;
        }
    }
    for (int r = 0; r < m; r++) {
        int best = NEG;
        for (int j = n; j >= 0; j--) {
            if (sd[r][j] > best) best = sd[r][j];
            suf[r][j] = best;
        }
    }

    int ans1 = 0;
    for (int l = 0; l < m; l++)
        for (int a = 0; a <= n; a++)
            if (dpf[l][a] >= 0) ans1 = max(ans1, min(a, dpf[l][a]));

    // val[l][r]: best answer when segment [l,r] belongs to one hall
    vector<vector<int>> val(m, vector<int>(m, NEG));
    for (int l = 0; l + 1 < m; l++) {
        for (int r = l + 1; r < m; r++) {
            int c = cnt[l][r];
            int v1 = combine(pre[l], suf[r], n, c, 0);   // segment in hall A
            int v2 = combine(pre[l], suf[r], n, 0, c);   // segment in hall B
            val[l][r] = max(v1, v2);
        }
    }

    // M[l][r] = max val[l'][r'] with l' <= l and r' >= r
    vector<vector<int>> M(m, vector<int>(m, NEG));
    for (int r = m - 1; r >= 0; r--) {
        for (int l = 0; l <= r; l++) {
            int best = (l < r ? val[l][r] : NEG);
            if (l > 0 && M[l - 1][r] > best) best = M[l - 1][r];
            if (r + 1 < m && M[l][r + 1] > best) best = M[l][r + 1];
            M[l][r] = best;
        }
    }

    printf("%d\n", ans1);
    for (int i = 0; i < n; i++) {
        int v = M[ls[i]][le[i]];
        if (v < 0) v = 0;
        printf("%d\n", v);
    }
    return 0;
}
