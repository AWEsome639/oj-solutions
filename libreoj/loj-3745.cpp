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
        long long v = (long long)b * f[j] % MOD;
        if (j > 0) v += (long long)a * f[j - 1] % MOD;
        g[j] = (int)(v % MOD);
    }
    for (int j = 0; j <= C; j++) f[j] = g[j];
}

// divide by (b + a*x), requires b != 0 (mod MOD)
void divide(int a, int b) {
    int q[25] = {0};
    int ib = inv[b];
    q[0] = (int)((long long)f[0] * ib % MOD);
    for (int j = 1; j <= C; j++) {
        int val = (f[j] - (int)((long long)a * q[j - 1] % MOD) + MOD) % MOD;
        q[j] = (int)((long long)val * ib % MOD);
    }
    for (int j = 0; j <= C; j++) f[j] = q[j];
}

int main() {
    inv[1] = 1;
    for (int i = 2; i < MOD; i++) inv[i] = (int)((long long)(MOD - MOD / i) * inv[MOD % i] % MOD);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> C;
    aa.resize(N + 1);
    bb.resize(N + 1);
    for (int i = 1; i <= N; i++) { long long x; cin >> x; aa[i] = (int)(x % MOD); }
    for (int i = 1; i <= N; i++) { long long x; cin >> x; bb[i] = (int)(x % MOD); }

    f[0] = 1;
    int zeroFactor = 0; // factor is 0 polynomial, i.e. a == b == 0 (mod MOD)
    int xCnt = 0;       // factors of form a*x, i.e. b == 0, a != 0 (mod MOD)
    int xProd = 1;      // product of a over those factors
    int zeroP = 0, P = 1;
    for (int i = 1; i <= N; i++) {
        int a = aa[i], b = bb[i];
        if (a == 0 && b == 0) {
            zeroFactor++;
        } else if (b == 0) {
            xCnt++;
            xProd = (int)((long long)xProd * a % MOD);
        } else {
            multiply(a, b);
        }
        int s = (a + b) % MOD;
        if (s == 0) zeroP++; else P = (int)((long long)P * s % MOD);
    }

    int Q;
    cin >> Q;
    while (Q--) {
        int p; long long na, nb;
        cin >> p >> na >> nb;
        int a = aa[p], b = bb[p];
        int naa = (int)(na % MOD), nbb = (int)(nb % MOD);

        // remove old factor
        if (a == 0 && b == 0) {
            zeroFactor--;
        } else if (b == 0) {
            xCnt--;
            xProd = (int)((long long)xProd * inv[a] % MOD);
        } else {
            divide(a, b);
        }
        int oldS = (a + b) % MOD;
        if (oldS == 0) zeroP--; else P = (int)((long long)P * inv[oldS] % MOD);

        // add new factor
        aa[p] = naa; bb[p] = nbb;
        if (naa == 0 && nbb == 0) {
            zeroFactor++;
        } else if (nbb == 0) {
            xCnt++;
            xProd = (int)((long long)xProd * naa % MOD);
        } else {
            multiply(naa, nbb);
        }
        int newS = (naa + nbb) % MOD;
        if (newS == 0) zeroP++; else P = (int)((long long)P * newS % MOD);

        if (zeroFactor > 0) {
            cout << 0 << "\n";
            continue;
        }
        int total = (zeroP > 0 ? 0 : P);
        int bad = 0;
        if (xCnt < C) {
            int sum = 0;
            for (int j = 0; j <= C - 1 - xCnt; j++) {
                sum += f[j];
                if (sum >= MOD) sum -= MOD;
            }
            bad = (int)((long long)xProd * sum % MOD);
        }
        int ans = (total - bad + MOD) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
// Time: O((N+Q) C), Memory: O(N+C)
