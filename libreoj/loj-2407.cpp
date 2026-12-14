#include <bits/stdc++.h>
// 2407: convex hull volume in (n-1)-dim space, answer = volume*(n-1)! mod 1e9+7
using namespace std;

typedef long long ll;
static const int P = 1000000007;
static const int N = 40;

int n;
int p[N][N], b[N][N];
long double a[N][N];

int add(int x, int y) { return x + y >= P ? x + y - P : x + y; }
int mul(int x, int y) { return (int)(1LL * x * y % P); }

int fpow(int x, int e) {
    int r = 1;
    while (e) {
        if (e & 1) r = mul(r, x);
        x = mul(x, x);
        e >>= 1;
    }
    return r;
}

// determinant of the (n-1)x(n-1) edge-vector matrix; real value tracked by a[][]
int guass() {
    long double res = 1;
    int prod = 1, sgn = 1;
    for (int i = 1; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            if (b[j][i]) {
                if (j != i) {
                    sgn *= -1;
                    res *= -1;
                    swap(b[i], b[j]);
                    swap(a[i], a[j]);
                }
                break;
            }
        }
        if (!b[i][i]) return 0;
        res *= a[i][i];
        prod = mul(prod, b[i][i]);
        int inv = fpow(b[i][i], P - 2);
        for (int j = i + 1; j < n; ++j) {
            long double t = -a[j][i] / a[i][i];
            int r = mul(P - b[j][i], inv);
            for (int k = 1; k < n; ++k) {
                a[j][k] += t * a[i][k];
                b[j][k] = add(b[j][k], mul(r, b[i][k]));
            }
        }
    }
    if (sgn == -1) prod = add(0, P - prod);
    if (res < 0) prod = add(0, P - prod);
    return prod;
}

void solve() {
    scanf("%d", &n);
    for (int i = 1; i <= n + 1; ++i)
        for (int j = 1; j < n; ++j)
            scanf("%d", &p[i][j]);

    int ans = 0;
    for (int ban = 1; ban <= n + 1; ++ban) {
        int x = (ban == 1 ? 2 : 1);
        int t = 0;
        for (int i = 1; i <= n + 1; ++i) {
            if (i == ban || i == x) continue;
            ++t;
            for (int j = 1; j < n; ++j) {
                a[t][j] = (long double)p[i][j] - p[x][j];
                b[t][j] = add(p[i][j], P - p[x][j]);
            }
        }
        ans = add(ans, guass());
    }
    ans = mul(ans, (P + 1) >> 1); // divide by 2
    printf("%d\n", ans);
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) solve();
    return 0;
}
