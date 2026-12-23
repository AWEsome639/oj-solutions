#include <bits/stdc++.h>
using namespace std;
static const int BUF = 1 << 20;
static char buf[BUF];
static int pos = 0, len = 0;
inline int gc() {
    if (pos >= len) {
        len = (int)fread(buf, 1, BUF, stdin);
        pos = 0;
        if (len == 0) return -1;
    }
    return buf[pos++];
}
int main() {
    int T = 0;
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    while (c >= '0' && c <= '9') { T = T * 10 + (c - '0'); c = gc(); }
    string out;
    out.reserve(T * 24);
    while (T--) {
        int n = 0;
        c = gc();
        while (c != -1 && (c < '0' || c > '9')) c = gc();
        while (c >= '0' && c <= '9') { n = n * 10 + (c - '0'); c = gc(); }
        long long freq[1024] = {0};
        for (int i = 0; i < n; ++i) {
            int mask = 0;
            c = gc();
            while (c != -1 && (c < '0' || c > '9')) c = gc();
            while (c >= '0' && c <= '9') {
                mask |= 1 << (c - '0');
                c = gc();
            }
            ++freq[mask];
        }
        long long total = 1LL * n * (n - 1) / 2;
        long long disjoint = 0;
        for (int a = 0; a < 1024; ++a) {
            if (!freq[a]) continue;
            for (int b = a; b < 1024; ++b) {
                if (!freq[b] || (a & b)) continue;
                if (a == b) disjoint += freq[a] * (freq[a] - 1) / 2;
                else disjoint += freq[a] * freq[b];
            }
        }
        out += to_string(total - disjoint);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
