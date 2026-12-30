// LOJ #6864 数学人的基本素养
// Tunnell 定理（题目假定弱 BSD）：对无平方因子 s
//  s 奇数: F(s) = 2 G(s)，F: x^2+2y^2+8z^2=s, G: x^2+2y^2+32z^2=s
//  s 偶数: H(s/2) = 2 K(s/2)，H: x^2+4y^2+8z^2=s/2, K: x^2+4y^2+32z^2=s/2
#include <bits/stdc++.h>
using namespace std;

const int N = 500000;
long long b1[N + 1], b2[N + 1], F[N + 1], G[N + 1];
long long H[N / 2 + 1], K[N / 2 + 1];
int spf[N + 1], sf[N + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 1; i <= N; ++i) spf[i] = i;
    for (int i = 2; i * i <= N; ++i)
        if (spf[i] == i)
            for (int j = i * i; j <= N; j += i)
                if (spf[j] == j) spf[j] = i;

    for (int i = 1; i <= N; ++i) {
        int x = i, res = 1;
        while (x > 1) {
            int p = spf[x], odd = 0;
            while (x % p == 0) { x /= p; odd ^= 1; }
            if (odd) res *= p;
        }
        sf[i] = res;
    }

    // b1[t] = #(x,y): x^2 + 2 y^2 = t
    for (int y = 0; 2 * y * y <= N; ++y) {
        long long my = y ? 2 : 1;
        for (int x = 0; x * x <= N - 2 * y * y; ++x) {
            int t = x * x + 2 * y * y;
            b1[t] += my * (x ? 2 : 1);
        }
    }
    // b2[t] = #(x,y): x^2 + 4 y^2 = t
    for (int y = 0; 4 * y * y <= N; ++y) {
        long long my = y ? 2 : 1;
        for (int x = 0; x * x <= N - 4 * y * y; ++x) {
            int t = x * x + 4 * y * y;
            b2[t] += my * (x ? 2 : 1);
        }
    }

    for (int z = 0; 8 * z * z <= N; ++z) {
        long long mz = z ? 2 : 1;
        int base = 8 * z * z;
        for (int t = base; t <= N; ++t) F[t] += mz * b1[t - base];
    }
    for (int z = 0; 32 * z * z <= N; ++z) {
        long long mz = z ? 2 : 1;
        int base = 32 * z * z;
        for (int t = base; t <= N; ++t) G[t] += mz * b1[t - base];
    }

    const int M = N / 2;
    for (int z = 0; 8 * z * z <= M; ++z) {
        long long mz = z ? 2 : 1;
        int base = 8 * z * z;
        for (int t = base; t <= M; ++t) H[t] += mz * b2[t - base];
    }
    for (int z = 0; 32 * z * z <= M; ++z) {
        long long mz = z ? 2 : 1;
        int base = 32 * z * z;
        for (int t = base; t <= M; ++t) K[t] += mz * b2[t - base];
    }

    vector<long long> pref(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        int s = sf[i];
        bool v;
        if (s & 1) v = (F[s] == 2 * G[s]);
        else v = (H[s / 2] == 2 * K[s / 2]);
        pref[i] = pref[i - 1] + (v ? 1 : 0);
    }

    int L, R;
    cin >> L >> R;
    cout << pref[R] - pref[L - 1] << "\n";
    return 0;
}
