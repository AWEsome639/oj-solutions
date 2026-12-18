#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

static const ull MOD = 9223372036854775783ULL;
static const ull MASK = (1ULL << 63) - 1;

// MOD = 2^63 - 25, so 2^63 is congruent to 25 modulo MOD.
static inline ull mul_mod(ull a, ull b) {
    unsigned __int128 p = (unsigned __int128)a * b;
    ull lo = (ull)(p & MASK);
    ull hi = (ull)(p >> 63);

    unsigned __int128 t = (unsigned __int128)lo + (unsigned __int128)25 * hi;
    ull t0 = (ull)(t & MASK);
    ull t1 = (ull)(t >> 63);

    ull r = t0 + 25ULL * t1;
    if (r >= MOD) r -= MOD;
    return r;
}

struct Mat {
    ull a[4][4];
    Mat() { memset(a, 0, sizeof(a)); }
};

static Mat identity() {
    Mat r;
    for (int i = 0; i < 4; ++i) r.a[i][i] = 1;
    return r;
}

static Mat operator*(const Mat &x, const Mat &y) {
    Mat z;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            ull s = 0;
            for (int k = 0; k < 4; ++k) {
                s += mul_mod(x.a[i][k], y.a[k][j]);
                if (s >= MOD) s -= MOD;
            }
            z.a[i][j] = s;
        }
    }
    return z;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string n;
    cin >> n;

    size_t pos = n.find_first_not_of('0');
    if (pos == string::npos) {
        cout << 0 << '\n';
        return 0;
    }
    n = n.substr(pos);

    // Compute the decimal string n - 1.
    int i = (int)n.size() - 1;
    while (i >= 0 && n[i] == '0') {
        n[i] = '9';
        --i;
    }
    if (i < 0) {
        cout << 0 << '\n';
        return 0;
    }
    --n[i];

    pos = n.find_first_not_of('0');
    string e = (pos == string::npos) ? "0" : n.substr(pos);

    // State vector: [f(n), g(n), 2^n, 1]^T.
    Mat A;
    A.a[0][0] = 2; A.a[0][1] = 2; A.a[0][2] = 3; A.a[0][3] = MOD - 2;
    A.a[1][0] = 1; A.a[1][1] = 2; A.a[1][2] = 1; A.a[1][3] = MOD - 1;
    A.a[2][2] = 2;
    A.a[3][3] = 1;

    Mat pw[10];
    pw[0] = identity();
    for (int d = 1; d < 10; ++d) {
        pw[d] = pw[d - 1] * A;
    }

    // Decimal matrix exponentiation.
    Mat r = identity();
    for (char ch : e) {
        int d = ch - '0';
        Mat r2 = r * r;
        Mat r4 = r2 * r2;
        Mat r8 = r4 * r4;
        Mat r10 = r8 * r2;
        r = r10 * pw[d];
    }

    // Base case n = 1: f(1) = 1, g(1) = 0, 2^1 = 2.
    ull f1 = 1, g1 = 0, p1 = 2, one = 1;
    ull ans = (mul_mod(r.a[0][0], f1) + mul_mod(r.a[0][1], g1)) % MOD;
    ans = (ans + mul_mod(r.a[0][2], p1)) % MOD;
    ans = (ans + mul_mod(r.a[0][3], one)) % MOD;

    cout << ans << '\n';
    return 0;
}
