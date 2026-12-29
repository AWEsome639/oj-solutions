#include <bits/stdc++.h>
using namespace std;
int K, R;
long long MODP;
vector<long long> mul(const vector<long long>& A, const vector<long long>& B) {
    vector<long long> C(K, 0);
    for (int i = 0; i < K; i++) {
        if (!A[i]) continue;
        for (int j = 0; j < K; j++) {
            if (!B[j]) continue;
            int t = i + j; if (t >= K) t -= K;
            C[t] = (C[t] + A[i] * B[j]) % MODP;
        }
    }
    return C;
}
int main() {
    long long n;
    if (!(cin >> n >> MODP >> K >> R)) return 0;
    vector<long long> base(K, 0), res(K, 0);
    res[0] = 1 % MODP;
    base[0] = (base[0] + 1) % MODP;
    base[1 % K] = (base[1 % K] + 1) % MODP;
    long long e = n * (long long)K;
    while (e > 0) {
        if (e & 1) res = mul(res, base);
        base = mul(base, base);
        e >>= 1;
    }
    cout << res[R % K] % MODP << "\n";
    return 0;
}
