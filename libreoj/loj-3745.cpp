#include <bits/stdc++.h>
using namespace std;

static const int MOD = 10007;
int inv[MOD];

int N, C;
vector<int> aa, bb;
int f[25];

void multiply(int a, int b) {
    int g[25] = {0};
    for (int j = 0; j <= C; j++) {
        g[j] = (g[j] + b * f[j]) % MOD;
        if (j > 0) g[j] = (g[j] + a * f[j - 1]) % MOD;
    }
    for (int j = 0; j <= C; j++) f[j] = g[j];
}

void divide(int a, int b) {
    int q[25] = {0};
    if (b != 0) {
        int ib = inv[b];
        q[0] = f[0] * ib % MOD;
        for (int j = 1; j <= C; j++) {
            q[j] = ((f[j] - a * q[j - 1]) % MOD + MOD) * ib % MOD;
        }
    } else {
        // factor is a * z, a != 0
        int ia = inv[a];
        for (int j = 0; j < C; j++) {
            q[j] = f[j + 1] * ia % MOD;
        }
        q[C] = 0;
    }
    for (int j = 0; j <= C; j++) f[j] = q[j];
}

int main() {
    inv[1] = 1;
    for (int i = 2; i < MOD; i++) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> C;
    aa.resize(N + 1);
    bb.resize(N + 1);
    for (int i = 1; i <= N; i++) { long long x; cin >> x; aa[i] = x % MOD; }
    for (int i = 1; i <= N; i++) { long long x; cin >> x; bb[i] = x % MOD; }

    f[0] = 1;
    int zeroFactor = 0, zeroP = 0, P = 1;
    for (int i = 1; i <= N; i++) {
        if (aa[i] == 0 && bb[i] == 0) {
            zeroFactor++;
        } else {
            multiply(aa[i], bb[i]);
        }
        int s = (aa[i] + bb[i]) % MOD;
        if (s == 0) zeroP++; else P = P * s % MOD;
    }

    int Q;
    cin >> Q;
    while (Q--) {
        int p; long long na, nb;
        cin >> p >> na >> nb;
        int a = aa[p], b = bb[p];
        int naa = na % MOD, nbb = nb % MOD;

        // remove old
        if (a == 0 && b == 0) {
            zeroFactor--;
        } else {
            divide(a, b);
        }
        int oldS = (a + b) % MOD;
        if (oldS == 0) zeroP--; else P = P * inv[oldS] % MOD;

        // add new
        aa[p] = naa; bb[p] = nbb;
        if (naa == 0 && nbb == 0) {
            zeroFactor++;
        } else {
            multiply(naa, nbb);
        }
        int newS = (naa + nbb) % MOD;
        if (newS == 0) zeroP++; else P = P * newS % MOD;

        if (zeroFactor > 0) {
            cout << 0 << "\n";
            continue;
        }
        int total = (zeroP > 0 ? 0 : P);
        int bad = 0;
        for (int j = 0; j < C; j++) bad = (bad + f[j]) % MOD;
        int ans = (total - bad % MOD + MOD) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
// Time: O((N+Q) C), Memory: O(N+C)
