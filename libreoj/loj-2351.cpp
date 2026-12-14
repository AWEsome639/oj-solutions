#include <bits/stdc++.h>
using namespace std;

static char inbuf[1 << 22];

int main() {
    int L, Q;
    if (scanf("%d %d", &L, &Q) != 2) return 0;
    int N = 1 << L;
    static vector<int> a, low, high;
    a.assign(N, 0); low.assign(N, 0); high.assign(N, 0);
    {
        static string S;
        cin >> S;
        for (int i = 0; i < N; i++) a[i] = S[i] - '0';
    }
    low = a;
    for (int bit = 0; bit < L; bit++) {
        int b = 1 << bit;
        for (int mask = 0; mask < N; mask++) {
            if (mask & b) low[mask] += low[mask ^ b];
        }
    }
    high = a;
    for (int bit = 0; bit < L; bit++) {
        int b = 1 << bit;
        for (int mask = 0; mask < N; mask++) {
            if (!(mask & b)) high[mask] += high[mask | b];
        }
    }
    static vector<unsigned char> par;
    par.assign(N, 0);
    for (int i = 1; i < N; i++) par[i] = par[i >> 1] ^ (i & 1);
    string out;
    out.reserve((size_t)Q * 8);
    char line[32];
    for (int qi = 0; qi < Q; qi++) {
        char buf[32];
        if (scanf("%31s", buf) != 1) break;
        int m1 = 0, m0 = 0, mx = 0;
        int c0 = 0, c1 = 0, cx = 0;
        for (int j = 0; j < L; j++) {
            int bit = 1 << (L - 1 - j);
            if (buf[j] == '1') { m1 |= bit; c1++; }
            else if (buf[j] == '0') { m0 |= bit; c0++; }
            else { mx |= bit; cx++; }
        }
        long long ans = 0;
        if (cx <= c0 && cx <= c1) {
            int T = mx;
            while (true) { ans += a[m1 | T]; if (!T) break; T = (T - 1) & mx; }
        } else if (c1 <= c0) {
            int base = m1 | mx;
            int T = m1;
            while (true) {
                if (par[T]) ans -= low[base ^ T]; else ans += low[base ^ T];
                if (!T) break; T = (T - 1) & m1;
            }
        } else {
            int T = m0;
            while (true) {
                if (par[T]) ans -= high[m1 | T]; else ans += high[m1 | T];
                if (!T) break; T = (T - 1) & m0;
            }
        }
        int len = 0;
        if (ans == 0) line[len++] = '0';
        while (ans > 0) { line[len++] = char('0' + ans % 10); ans /= 10; }
        for (int k = len - 1; k >= 0; k--) out.push_back(line[k]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
