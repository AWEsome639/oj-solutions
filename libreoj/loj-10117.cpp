// LOJ #10117 「一本通 4.1 练习 2」简单题 (CQOI 2006)
// 区间 [L,R] 取反 0/1，单点询问：差分 + 树状数组，问询值 = 覆盖次数奇偶
// 时间 O((n+m) log n)，空间 O(n)
#include <cstdio>
#include <cstddef>
#include <string>

static int n, m;
static int bit[100005];

static inline void add(int i, int v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}

static inline int query(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    static char buf[1 << 25];   // 输入上界约 7.5 MB（5e5 行 × 15B），32 MB 留足余量
    size_t len = fread(buf, 1, sizeof(buf), stdin);
    size_t pos = 0;
    int ok = 1;
    auto rd = [&](int &out) {
        while (pos < len && (buf[pos] < '0' || buf[pos] > '9')) pos++;
        if (pos >= len) { ok = 0; out = 0; return; }
        out = 0;
        while (pos < len && buf[pos] >= '0' && buf[pos] <= '9')
            out = out * 10 + (buf[pos++] - '0');
    };

    rd(n); rd(m);
    if (!ok) return 0;

    std::string out;
    out.reserve((size_t)m * 2 + 16);
    for (int q = 0; q < m; q++) {
        int t; rd(t);
        if (!ok) break;
        if (t == 1) {
            int L, R; rd(L); rd(R);
            if (!ok) break;
            if (L > R) { int tmp = L; L = R; R = tmp; }
            add(L, 1);
            add(R + 1, 1);   // R+1 > n 时 add 循环条件 i<=n 自动空转
        } else {
            int i; rd(i);
            if (!ok) break;
            if (!out.empty()) out.push_back('\n');
            out.push_back((char)('0' + (query(i) & 1)));
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
