#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
static const int S = 16;
using Mat = array<array<long long, S>, S>;
static Mat mulMat(const Mat& A, const Mat& B) {
    Mat C{};
    for (int i = 0; i < S; i++) {
        for (int k = 0; k < S; k++) {
            long long a = A[i][k];
            if (!a) continue;
            for (int j = 0; j < S; j++) {
                C[i][j] = (C[i][j] + a * B[k][j]) % MOD;
            }
        }
    }
    return C;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Mat M{};
    for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) {
        int state = a * 4 + b;
        for (int c = 0; c < 4; c++) {
            bool distinct = (a != b && a != c && b != c);
            bool hasWhite = (a == 0 || b == 0 || c == 0);
            if (distinct || hasWhite) {
                int ns = b * 4 + c;
                M[state][ns] = (M[state][ns] + 1) % MOD;
            }
        }
    }
    vector<Mat> pw(31);
    pw[0] = M;
    for (int k = 1; k <= 30; k++) pw[k] = mulMat(pw[k-1], pw[k-1]);
    int T;
    if (!(cin >> T)) return 0;
    unordered_map<long long, long long> cache;
    cache.reserve(1024);
    while (T--) {
        long long n; cin >> n;
        if (n == 1) { cout << 4 << '\n'; continue; }
        if (n == 2) { cout << 16 << '\n'; continue; }
        auto it = cache.find(n);
        if (it != cache.end()) { cout << it->second << '\n'; continue; }
        long long e = n - 2;
        array<long long,S> v{};
        for (int i = 0; i < S; i++) v[i] = 1;
        int bit = 0;
        while (e > 0) {
            if (e & 1) {
                array<long long,S> nv{};
                for (int j = 0; j < S; j++) {
                    unsigned long long acc = 0;
                    for (int i = 0; i < S; i++) acc += (unsigned long long)v[i] * (unsigned long long)pw[bit][i][j];
                    nv[j] = (long long)(acc % MOD);
                }
                v = nv;
            }
            bit++;
            e >>= 1;
        }
        unsigned long long sum = 0;
        for (int i = 0; i < S; i++) sum += (unsigned long long)v[i];
        long long ans = (long long)(sum % MOD);
        cache[n] = ans;
        cout << ans << '\n';
    }
    return 0;
}
