// BZOJ P4894 "Talent" (Hydro problem id 4444).
// Count the number of ways to choose one prerequisite for every talent
// except talent 1, so that the chosen dependency edges form a spanning
// arborescence rooted at talent 1.  This is the directed Matrix-Tree
// theorem: the answer is the determinant of the in-degree Laplacian with
// the row and the column of the root removed, taken modulo 1e9+7.
#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007LL;
const int MAXN = 305;

int n;
ll mat[MAXN][MAXN];

ll mod_pow(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

// Determinant of the leading sz x sz block, modulo MOD.
ll determinant(int sz) {
    ll det = 1;
    for (int i = 0; i < sz; ++i) {
        int piv = -1;
        for (int r = i; r < sz; ++r) {
            if (mat[r][i] != 0) { piv = r; break; }
        }
        if (piv < 0) return 0;              // singular over the field
        if (piv != i) {
            for (int c = 0; c < sz; ++c) swap(mat[i][c], mat[piv][c]);
            det = (MOD - det) % MOD;        // one row swap flips the sign
        }
        det = det * mat[i][i] % MOD;
        ll inv = mod_pow(mat[i][i], MOD - 2);   // MOD is prime
        for (int r = i + 1; r < sz; ++r) {
            if (mat[r][i] == 0) continue;
            ll f = mat[r][i] * inv % MOD;
            for (int c = i; c < sz; ++c) {
                mat[r][c] = (mat[r][c] - f * mat[i][c]) % MOD;
                if (mat[r][c] < 0) mat[r][c] += MOD;
            }
        }
    }
    return det % MOD;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 1) { printf("1\n"); return 0; }
    // Read the n*n 0/1 matrix; the blank before %c also accepts rows that
    // are separated by spaces, so both "0110" and "0 1 1 0" work.
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            char ch = '0';
            if (scanf(" %c", &ch) != 1) ch = '0';
            if (ch == '1') {
                // For every arc i -> j: in-degree(j) grows by one and the
                // off-diagonal entry (j, i) of the Laplacian becomes -1.
                mat[j][j] += 1;
                if (j != i) mat[j][i] -= 1;
            }
        }
    }
    // Delete the row and the column of the root (talent 1, 0-based index 0).
    for (int i = 1; i < n; ++i) {
        for (int j = 1; j < n; ++j) {
            ll v = mat[i][j] % MOD;
            if (v < 0) v += MOD;
            mat[i - 1][j - 1] = v;
        }
    }
    printf("%lld\n", determinant(n - 1));
    return 0;
}
