// LOJ 10175 「一本通 5.5 例 1」滑动窗口
// 单调队列：第一行所有窗口最小值，第二行所有窗口最大值。
#include <cstdio>
#include <vector>
using namespace std;

static char ib[1 << 22], ob[1 << 22];
static int ip = 0, il = 0, opos = 0;

static inline int gc() {
    if (ip == il) { il = (int)fread(ib, 1, sizeof(ib), stdin); ip = 0; if (il <= 0) return -1; }
    return ib[ip++];
}
static inline bool rd(long long &x) {
    int c = gc();
    while (c != -1 && !(c == '-' || (c >= '0' && c <= '9'))) c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
    return true;
}
static inline void wc(char ch) {
    if (opos == (int)sizeof(ob)) { fwrite(ob, 1, opos, stdout); opos = 0; }
    ob[opos++] = ch;
}
static inline void wn(long long v) {
    if (v < 0) { wc('-'); v = -v; }
    char t[24]; int n = 0;
    if (v == 0) t[n++] = '0';
    while (v) { t[n++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (n--) wc(t[n]);
}

int main() {
    long long tn, tk;
    if (!rd(tn)) return 0;
    if (!rd(tk)) return 0;
    int N = (int)tn, K = (int)tk;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) rd(a[i]);

    vector<int> dq(N);
    int h = 0, t = 0;
    for (int i = 0; i < N; i++) {
        while (t > h && a[dq[t - 1]] >= a[i]) t--;
        dq[t++] = i;
        while (dq[h] <= i - K) h++;
        if (i >= K - 1) { if (i > K - 1) wc(' '); wn(a[dq[h]]); }
    }
    wc('\n');
    h = t = 0;
    for (int i = 0; i < N; i++) {
        while (t > h && a[dq[t - 1]] <= a[i]) t--;
        dq[t++] = i;
        while (dq[h] <= i - K) h++;
        if (i >= K - 1) { if (i > K - 1) wc(' '); wn(a[dq[h]]); }
    }
    wc('\n');
    if (opos) fwrite(ob, 1, opos, stdout);
    return 0;
}
