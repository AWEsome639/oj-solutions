#include <bits/stdc++.h>
using namespace std;
static int J[1001][1001];
static inline int readInt() {
    int x = 0, c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    for (int o = 1; o <= 1000; ++o) {
        J[o][1] = 0;
        for (int n = 2; n <= 1000; ++n) J[o][n] = (J[o][n - 1] + o) % n;
    }
    int T = readInt();
    string out;
    out.reserve((size_t)T * 5);
    while (T--) {
        int n = readInt(), m = readInt(), o = readInt();
        int ans = ((m % n) + J[o][n]) % n + 1;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
