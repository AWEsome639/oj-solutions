#include <bits/stdc++.h>
using namespace std;
static inline int readInt() {
    int x = 0, c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    int n = readInt(), q = readInt();
    vector<int> bit(n + 2, 0);
    vector<unsigned char> marked(n + 2, 0);
    auto add = [&](int idx) {
        for (int i = idx; i <= n; i += i & -i) bit[i]++;
    };
    auto prefix = [&](int idx) {
        int s = 0;
        for (int i = idx; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    int highMask = 1;
    while ((highMask << 1) <= n) highMask <<= 1;
    auto kth = [&](int k) {
        int idx = 0;
        for (int step = highMask; step > 0; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n && bit[nxt] < k) { idx = nxt; k -= bit[nxt]; }
        }
        return idx + 1;
    };
    int total = 0;
    string out;
    out.reserve((size_t)q * 3);
    for (int i = 0; i < q; ++i) {
        int type = readInt(), x = readInt();
        if (type == 1) {
            if (!marked[x]) { marked[x] = 1; add(x); ++total; }
        } else {
            int before = prefix(x - 1);
            int ans;
            if (before == total) ans = -1;
            else ans = kth(before + 1);
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
