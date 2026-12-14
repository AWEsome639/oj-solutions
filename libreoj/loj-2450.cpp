#include <bits/stdc++.h>
// 2450 Sheep: convex polygon triangulation, every triangle has even sheep count.
// Region parity R[i][j] = parity of sheep inside the convex chain region i..j.
// Triangle (i,k,j) is even iff R[i][j] xor R[i][k] xor R[k][j] == 0.
using namespace std;

struct P { long long x, y; };

int n, k, mod;
vector<P> v, sheep;
vector<vector<int>> R;

int main() {
    scanf("%d %d %d", &n, &k, &mod);
    v.resize(n);
    sheep.resize(k);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &v[i].x, &v[i].y);
    for (int i = 0; i < k; ++i) scanf("%lld %lld", &sheep[i].x, &sheep[i].y);

    R.assign(n, vector<int>(n, 0));

    // For each pole i, sort sheep by polar angle; the chain region i..j is the
    // angular wedge between ray i->(i+1) and ray i->j.
    for (int i = 0; i < n; ++i) {
        vector<long double> ang;
        ang.reserve(k);
        for (const P &p : sheep) {
            long double a = atan2l((long double)(p.y - v[i].y),
                                   (long double)(p.x - v[i].x));
            ang.push_back(a);
        }
        sort(ang.begin(), ang.end());
        for (int j = i + 1; j < n; ++j) {
            if (j == i + 1) { R[i][j] = 0; continue; }
            long double a = atan2l((long double)(v[i+1].y - v[i].y),
                                   (long double)(v[i+1].x - v[i].x));
            long double b = atan2l((long double)(v[j].y - v[i].y),
                                   (long double)(v[j].x - v[i].x));
            if (b < a) swap(a, b);
            bool wrap = (b - a > acosl(-1.0L));
            int cnt = 0;
            if (!wrap) {
                auto l = lower_bound(ang.begin(), ang.end(), a);
                auto r = upper_bound(ang.begin(), ang.end(), b);
                cnt = (int)(r - l);
            } else {
                auto l = upper_bound(ang.begin(), ang.end(), a);
                auto r = lower_bound(ang.begin(), ang.end(), b);
                cnt = (int)(l - ang.begin() + ang.end() - r);
            }
            R[i][j] = cnt & 1;
        }
    }

    // Interval DP over the convex polygon.
    vector<vector<int>> f(n, vector<int>(n, 0));
    for (int i = 0; i + 1 < n; ++i) f[i][i+1] = 1 % mod;
    for (int len = 2; len < n; ++len) {
        for (int i = 0; i + len < n; ++i) {
            int j = i + len;
            long long sum = 0;
            for (int kk = i + 1; kk < j; ++kk) {
                int tri = R[i][j] ^ R[i][kk] ^ R[kk][j];
                if (tri == 0) {
                    sum += (long long)f[i][kk] * f[kk][j];
                    if (sum >= (1LL << 62)) sum %= mod;
                }
            }
            f[i][j] = (int)(sum % mod);
        }
    }
    printf("%d\n", f[0][n-1] % mod);
    return 0;
}
