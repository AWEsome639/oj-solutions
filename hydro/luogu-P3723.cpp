#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef complex<double> cd;

// Iterative radix-2 FFT. invert = true means inverse transform.
static void fft(vector<cd> &a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    const double PI = acos(-1.0);
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2.0 * PI / len * (invert ? -1.0 : 1.0);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1.0, 0.0);
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                cd u = a[i + j];
                cd v = a[i + j + half] * w;
                a[i + j] = u + v;
                a[i + j + half] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        for (int i = 0; i < n; i++) a[i] /= (double)n;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    if (!(cin >> n >> m)) return 0;

    vector<ll> x(n), y(n);
    ll sx = 0, sy = 0, sx2 = 0, sy2 = 0;
    for (int i = 0; i < n; i++) {
        cin >> x[i];
        sx += x[i];
        sx2 += x[i] * x[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> y[i];
        sy += y[i];
        sy2 += y[i] * y[i];
    }

    // sum (x_i + c - y_i)^2 = sum (x_i - y_i)^2 + 2c*(sx-sy) + n*c^2
    // The first term depends on the rotation, the other two do not.
    // So find the best rotation first, then the best integer c.
    // Best rotation maximizes sum x_i * y_{i-k}, a cyclic cross correlation.

    int sz = 1;
    while (sz < 3 * n) sz <<= 1;
    vector<cd> A(sz), B(sz);
    for (int i = 0; i < 2 * n; i++) A[i] = cd((double)x[i % n], 0.0);
    for (int i = 0; i < n; i++) B[i] = cd((double)y[n - 1 - i], 0.0);

    fft(A, false);
    fft(B, false);
    for (int i = 0; i < sz; i++) A[i] *= B[i];
    fft(A, true);

    // conv[n - 1 + k] = sum_p x[p] * y[(p - k + n) mod n]
    double bestV = -1e100;
    for (int k = 0; k < n; k++) {
        double v = A[n - 1 + k].real();
        if (v > bestV) bestV = v;
    }

    // FFT results are inexact, so recheck the leading candidates exactly.
    vector<int> cand;
    for (int k = 0; k < n && (int)cand.size() < 16; k++) {
        if (A[n - 1 + k].real() >= bestV - 1.0) cand.push_back(k);
    }

    ll bestCross = LLONG_MIN;
    for (size_t t = 0; t < cand.size(); t++) {
        int k = cand[t];
        ll cur = 0;
        for (int p = 0; p < n; p++) {
            int q = (p - k + n) % n;
            cur += x[p] * y[q];
        }
        if (cur > bestCross) bestCross = cur;
    }

    ll rot = sx2 + sy2 - 2 * bestCross;

    // f(c) = n*c^2 + 2*(sx-sy)*c is convex in c, so only integers
    // around the real minimum -(sx-sy)/n need to be tested.
    ll S = sx - sy;
    ll base = (ll)floor((double)(-S) / (double)n);
    ll bestF = LLONG_MAX;
    for (int d = -1; d <= 2; d++) {
        ll c = base + d;
        ll f = (ll)n * c * c + 2 * S * c;
        if (f < bestF) bestF = f;
    }

    cout << rot + bestF << "\n";
    return 0;
}
