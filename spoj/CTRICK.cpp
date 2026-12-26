#include <bits/stdc++.h>
using namespace std;

static vector<int> bit_;
static int n_;
static void bitAdd(int i, int delta) {
    for (; i <= n_; i += i & -i) bit_[i] += delta;
}
static int kth(int k) {
    int idx = 0;
    int step = 1;
    while ((step << 1) <= n_) step <<= 1;
    for (; step > 0; step >>= 1) {
        int nxt = idx + step;
        if (nxt <= n_ && bit_[nxt] < k) {
            idx = nxt;
            k -= bit_[nxt];
        }
    }
    return idx + 1;
}

int main() {
    int tc;
    if (scanf("%d", &tc) != 1) return 0;
    string out;
    while (tc--) {
        scanf("%d", &n_);
        bit_.assign(n_ + 1, 0);
        for (int i = 1; i <= n_; i++) bit_[i] = i & -i;
        vector<int> ans(n_ + 1, 0);
        int r = 0;
        for (int i = 1; i <= n_; i++) {
            int m = n_ - i + 1;
            r = (r + i) % m;
            int pos = kth(r + 1);
            ans[pos] = i;
            bitAdd(pos, -1);
            if (m > 1) r = r % (m - 1);
        }
        for (int i = 1; i <= n_; i++) {
            if (i > 1) out.push_back(' ');
            out += to_string(ans[i]);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
