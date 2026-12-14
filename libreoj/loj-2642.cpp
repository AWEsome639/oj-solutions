#include <bits/stdc++.h>
using namespace std;
typedef complex<double> cd;
const double PI = acos(-1.0);

void fft(vector<cd>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2.0 * PI / len * (inv ? -1.0 : 1.0);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }
    if (inv) for (cd& x : a) x /= n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    const string alpha = "ATCG";
    while (T--) {
        string S, P; cin >> S >> P;
        int n = (int)S.size(), m = (int)P.size();
        if (m > n) { cout << 0 << "\n"; continue; }
        int N = 1;
        while (N < n + m - 1) N <<= 1;
        vector<int> match(n, 0);
        for (int c = 0; c < 4; c++) {
            vector<cd> A(N, 0), B(N, 0);
            for (int i = 0; i < n; i++) A[i] = (S[i] == alpha[c]);
            for (int i = 0; i < m; i++) B[i] = (P[m-1-i] == alpha[c]);
            fft(A, false); fft(B, false);
            for (int i = 0; i < N; i++) A[i] *= B[i];
            fft(A, true);
            for (int t = 0; t <= n - m; t++)
                match[t] += (int)(A[t + m - 1].real() + 0.5);
        }
        int ans = 0;
        for (int t = 0; t <= n - m; t++)
            if (m - match[t] <= 3) ans++;
        cout << ans << "\n";
    }
    return 0;
}
// Time: O(T * 4 * N log N), Memory: O(N)
