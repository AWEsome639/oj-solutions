#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static int n;
static ll P;

struct Mat {
    int a[70][70];
};

static Mat MA, MB;

static void matMul(const Mat &X, const Mat &Y, Mat &Z) {
    static ull acc[70];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) acc[j] = 0;
        const int *xi = X.a[i];
        for (int k = 0; k < n; k++) {
            int xv = xi[k];
            if (!xv) continue;
            const int *yk = Y.a[k];
            for (int j = 0; j < n; j++) acc[j] += (ull)xv * (ull)yk[j];
        }
        int *zi = Z.a[i];
        for (int j = 0; j < n; j++) zi[j] = (int)(acc[j] % (ull)P);
    }
}

static ll modPow(ll b, ll e) {
    ll r = 1 % P;
    b %= P;
    while (e > 0) {
        if (e & 1) r = r * b % P;
        b = b * b % P;
        e >>= 1;
    }
    return r;
}

static Mat matPow(const Mat &X, ll e) {
    static Mat base, res, tmp;
    base = X;
    memset(&res, 0, sizeof(res));
    for (int i = 0; i < n; i++) res.a[i][i] = 1 % (int)P;
    while (e > 0) {
        if (e & 1) {
            matMul(res, base, tmp);
            res = tmp;
        }
        e >>= 1;
        if (e) {
            matMul(base, base, tmp);
            base = tmp;
        }
    }
    return res;
}

static ull hashMat(const Mat &X) {
    ull h = 1469598103934665603ULL;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            h ^= (ull)(X.a[i][j] + 1);
            h *= 1099511628211ULL;
        }
    return h;
}

static ll aug[70][140];

static bool matInv(const Mat &X, Mat &R) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) aug[i][j] = X.a[i][j] % P;
        for (int j = 0; j < n; j++) aug[i][n + j] = (i == j) ? 1 : 0;
    }
    for (int col = 0; col < n; col++) {
        int piv = -1;
        for (int r = col; r < n; r++)
            if (aug[r][col] % P != 0) {
                piv = r;
                break;
            }
        if (piv < 0) return false;
        if (piv != col)
            for (int j = 0; j < 2 * n; j++) swap(aug[piv][j], aug[col][j]);
        ll inv = modPow(aug[col][col], P - 2);
        for (int j = 0; j < 2 * n; j++) aug[col][j] = aug[col][j] * inv % P;
        for (int r = 0; r < n; r++) {
            if (r == col) continue;
            ll f = aug[r][col] % P;
            if (!f) continue;
            for (int j = 0; j < 2 * n; j++) {
                aug[r][j] = (aug[r][j] - f * aug[col][j]) % P;
                if (aug[r][j] < 0) aug[r][j] += P;
            }
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) R.a[i][j] = (int)aug[i][n + j];
    return true;
}

static bool matEq(const Mat &X, const Mat &Y) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (X.a[i][j] % P != Y.a[i][j] % P) return false;
    return true;
}

int main() {
    if (scanf("%d %lld", &n, &P) != 2) return 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%d", &MA.a[i][j]);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%d", &MB.a[i][j]);

    int m = 1;
    while ((ll)m * (ll)m < P) m++;

    unordered_map<ull, vector<int> > baby;
    baby.reserve((size_t)m * 4 + 16);

    Mat cur, nxt;
    memset(&cur, 0, sizeof(cur));
    for (int i = 0; i < n; i++) cur.a[i][i] = 1 % (int)P;
    for (int j = 0; j < m; j++) {
        baby[hashMat(cur)].push_back(j);
        matMul(cur, MA, nxt);
        cur = nxt;
    }

    Mat Ai;
    if (!matInv(MA, Ai)) {
        printf("0\n");
        return 0;
    }
    Mat Am = matPow(Ai, m);

    ll best = -1;
    Mat bc = MB;
    Mat tmp;
    for (int i = 0; i <= m; i++) {
        unordered_map<ull, vector<int> >::iterator it = baby.find(hashMat(bc));
        if (it != baby.end()) {
            const vector<int> &v = it->second;
            for (size_t t = 0; t < v.size(); t++) {
                ll x = (ll)i * m + v[t];
                if (x <= 0) continue;
                if (best != -1 && x >= best) continue;
                Mat pw = matPow(MA, x);
                if (matEq(pw, MB)) best = x;
            }
        }
        matMul(Am, bc, tmp);
        bc = tmp;
    }
    printf("%lld\n", best);
    return 0;
}
