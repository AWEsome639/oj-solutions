#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

int main() {
    int n, q;
    long long P;
    scanf("%d %d %lld", &n, &q, &P);

    vector<long long> divs;
    for (long long i = 1; i * i <= P; ++i) {
        if (P % i == 0) {
            divs.push_back(i);
            if (i * i != P) divs.push_back(P / i);
        }
    }
    sort(divs.begin(), divs.end());
    int D = (int)divs.size();

    vector<int> idx(D, -1);
    vector<long long> cnt(D, 0), cntDiv(D, 0), f(D, 0);

    for (int i = 0; i < n; ++i) {
        long long v; scanf("%lld", &v);
        long long g = gcdll(v, P);
        int p = (int)(lower_bound(divs.begin(), divs.end(), g) - divs.begin());
        cnt[p]++;
    }

    for (int i = 0; i < D; ++i) {
        for (int j = 0; j < D; ++j) {
            if (divs[j] % divs[i] == 0) cntDiv[i] += cnt[j];
        }
    }

    vector<long long> pw2(n + 1);
    pw2[0] = 1;
    for (int i = 1; i <= n; ++i) pw2[i] = pw2[i - 1] * 2 % MOD;

    for (int i = D - 1; i >= 0; --i) {
        f[i] = pw2[(int)cntDiv[i]];
        for (int j = i + 1; j < D; ++j) {
            if (divs[j] % divs[i] == 0) f[i] = (f[i] - f[j] + MOD) % MOD;
        }
    }

    vector<long long> gsum(D, 0);
    for (int i = 0; i < D; ++i) {
        for (int j = 0; j <= i; ++j) {
            if (divs[i] % divs[j] == 0) gsum[i] = (gsum[i] + f[j]) % MOD;
        }
    }

    while (q--) {
        long long w; scanf("%lld", &w);
        long long g = gcdll(w, P);
        int p = (int)(lower_bound(divs.begin(), divs.end(), g) - divs.begin());
        printf("%lld\n", gsum[p]);
    }
    return 0;
}
// Time: O(n log P + D^2 + q), Memory: O(n + D)
