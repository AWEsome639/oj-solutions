#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const long long P = 91138233;
const long long Q = 97266353;

int n, m;
vector<string> orig, B;
vector<vector<long long>> pref;
vector<long long> pwP, pwQ, ivP, ivQ;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}

long long rectHash(int r, int c, int h, int w) {
    long long raw = pref[r+h][c+w] - pref[r][c+w] - pref[r+h][c] + pref[r][c];
    raw %= MOD; if (raw < 0) raw += MOD;
    raw = raw * ivP[r] % MOD * ivQ[c] % MOD;
    return raw;
}

int compare(int r, int c, int r2, int c2) {
    int lo = 0, hi = n, diffRow = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (rectHash(r, c, mid + 1, m) == rectHash(r2, c2, mid + 1, m)) lo = mid + 1;
        else { diffRow = mid; hi = mid; }
    }
    if (diffRow == n) return 0;
    int row = diffRow;
    int lo2 = 0, hi2 = m, diffCol = m;
    while (lo2 < hi2) {
        int mid = (lo2 + hi2) / 2;
        long long h1 = rectHash(r + row, c, 1, mid + 1);
        long long h2 = rectHash(r2 + row, c2, 1, mid + 1);
        if (h1 == h2) lo2 = mid + 1;
        else { diffCol = mid; hi2 = mid; }
    }
    char a = B[r+row][c+diffCol];
    char b = B[r2+row][c2+diffCol];
    return a < b ? -1 : 1;
}

int main() {
    scanf("%d%d", &n, &m);
    orig.resize(n);
    for (int i = 0; i < n; i++) {
        char buf[1005]; scanf("%s", buf);
        orig[i] = buf;
    }
    B.assign(2 * n, string(2 * m, ' '));
    for (int i = 0; i < 2 * n; i++)
        for (int j = 0; j < 2 * m; j++)
            B[i][j] = orig[i % n][j % m];

    int R = 2 * n, C = 2 * m;
    pwP.assign(R + 2, 1); pwQ.assign(C + 2, 1);
    for (int i = 1; i <= R; i++) pwP[i] = pwP[i-1] * P % MOD;
    for (int j = 1; j <= C; j++) pwQ[j] = pwQ[j-1] * Q % MOD;
    ivP.assign(R + 2, 1); ivQ.assign(C + 2, 1);
    ivP[R] = modpow(pwP[R], MOD - 2);
    ivQ[C] = modpow(pwQ[C], MOD - 2);
    for (int i = R - 1; i >= 0; i--) ivP[i] = ivP[i+1] * P % MOD;
    for (int j = C - 1; j >= 0; j--) ivQ[j] = ivQ[j+1] * Q % MOD;

    pref.assign(R + 1, vector<long long>(C + 1, 0));
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            long long v = (long long)B[i][j] * pwP[i] % MOD * pwQ[j] % MOD;
            pref[i+1][j+1] = (pref[i][j+1] + pref[i+1][j] - pref[i][j] + v) % MOD;
            if (pref[i+1][j+1] < 0) pref[i+1][j+1] += MOD;
        }
    }

    int br = 0, bc = 0;
    for (int r = 0; r < n; r++)
        for (int c = 0; c < m; c++)
            if (compare(r, c, br, bc) < 0) { br = r; bc = c; }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) putchar(B[br+i][bc+j]);
        putchar('\n');
    }
    return 0;
}
// Time: O(nm (log n + log m)), Memory: O(nm)
