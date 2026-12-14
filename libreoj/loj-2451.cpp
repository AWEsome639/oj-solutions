#include <bits/stdc++.h>
using namespace std;

/* POI 2010 CHO-Hamsters.
   Find the shortest string S that contains at least m total occurrences of
   the n given words (overlap allowed, words do not contain each other).
   Let overlap(a,b) = longest suffix of word a that is a prefix of word b.
   Appending b after a adds len[b] - overlap(a,b) letters.
   dp[1][i] = len[i]; after m occurrences,
   dp[m][i] = min_k dp[m-1][k] + (len[i] - overlap(k,i)).
   This is a shortest walk on n nodes solved with min-plus matrix
   exponentiation over m-1 transitions. */

static const int MAXN = 205;
static const long long INF = LLONG_MAX / 4;

int n;
long long m;
string s[MAXN];
int len[MAXN];
int ov[MAXN][MAXN];

struct Matrix {
    long long a[MAXN][MAXN];
    Matrix() {
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) a[i][j] = INF;
    }
};

Matrix mul(const Matrix& A, const Matrix& B) {
    Matrix C;
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (A.a[i][k] >= INF) continue;
            long long aik = A.a[i][k];
            for (int j = 0; j < n; ++j) {
                if (B.a[k][j] >= INF) continue;
                long long v = aik + B.a[k][j];
                if (v < C.a[i][j]) C.a[i][j] = v;
            }
        }
    }
    return C;
}

Matrix power(Matrix base, long long e) {
    Matrix res;
    for (int i = 0; i < n; ++i) res.a[i][i] = 0;
    while (e > 0) {
        if (e & 1) res = mul(res, base);
        base = mul(base, base);
        e >>= 1;
    }
    return res;
}

/* longest proper suffix of a that equals a prefix of b, via KMP on
   b + '#' + a. The full match (only possible when a == b) is replaced by
   the longest proper border of b. */
int calcOverlap(const string& a, const string& b) {
    string t = b + "#" + a;
    int L = (int)t.size();
    vector<int> pi(L, 0);
    for (int i = 1; i < L; ++i) {
        int j = pi[i - 1];
        while (j > 0 && t[i] != t[j]) j = pi[j - 1];
        if (t[i] == t[j]) ++j;
        pi[i] = j;
    }
    int res = pi[L - 1];
    if (res == (int)b.size()) {
        vector<int> pb(b.size(), 0);
        for (int i = 1; i < (int)b.size(); ++i) {
            int j = pb[i - 1];
            while (j > 0 && b[i] != b[j]) j = pb[j - 1];
            if (b[i] == b[j]) ++j;
            pb[i] = j;
        }
        res = pb[(int)b.size() - 1];
    }
    return res;
}

int main() {
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        char buf[100005];
        scanf("%s", buf);
        s[i] = buf;
        len[i] = (int)s[i].size();
    }

    for (int a = 0; a < n; ++a)
        for (int b = 0; b < n; ++b)
            ov[a][b] = calcOverlap(s[a], s[b]);

    Matrix T;
    for (int a = 0; a < n; ++a)
        for (int b = 0; b < n; ++b)
            T.a[a][b] = len[b] - ov[a][b];

    Matrix P = power(T, m - 1);

    long long ans = INF;
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (P.a[k][i] >= INF) continue;
            ans = min(ans, (long long)len[k] + P.a[k][i]);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
