#include <bits/stdc++.h>
using namespace std;
static inline int readInt() {
    int x = 0, f = 1, c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    if (c == '-') { f = -1; c = getchar(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * f;
}
int main() {
    int N = readInt(), Q = readInt();
    vector<long long> P(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        int v = readInt();
        P[i] = P[i - 1] + v;
    }
    const int B = 120;
    vector<vector<long long>> H(B + 1);
    for (int k = 1; k <= B && k <= N; ++k) {
        H[k].resize(N - k + 1);
        for (int x = 0; x <= N - k; ++x) {
            long long G = P[x + k] - P[x];
            H[k][x] = G - (x >= k ? H[k][x - k] : 0);
        }
    }
    string out;
    char buf[32];
    for (int qi = 0; qi < Q; ++qi) {
        int i = readInt(), j = readInt(), k = readInt();
        int len = j - i + 1;
        int m = len / k;
        long long ans;
        if (k <= B) {
            int x = j - k;
            long long h = H[k][x];
            ans = ((m - 1) & 1) ? -h : h;
            int y = x - m * k;
            if (y >= 0) ans += H[k][y];
        } else {
            ans = 0;
            int sign = 1;
            for (int t = 0; t < m; ++t) {
                int l = i + t * k;
                int r = l + k - 1;
                long long bs = P[r] - P[l - 1];
                ans += sign * bs;
                sign = -sign;
            }
        }
        int pos = 0;
        if (ans < 0) { out.push_back('-'); ans = -ans; }
        if (ans == 0) buf[pos++] = '0';
        while (ans > 0) { buf[pos++] = char('0' + ans % 10); ans /= 10; }
        while (pos > 0) out.push_back(buf[--pos]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
