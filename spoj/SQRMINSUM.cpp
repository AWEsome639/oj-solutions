#include <bits/stdc++.h>
using namespace std;
static const int MAXL = 10000;
static int g[MAXL + 1];
static inline int isqrti(int x) {
    int r = (int)std::sqrt((double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}
int main() {
    for (int x = 2; x <= MAXL; ++x) g[x] = x - isqrti(x);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static int extraCnt[128];
    string out;
    char buf[32];
    while (T--) {
        int l, k;
        scanf("%d %d", &l, &k);
        long long total = 1LL * l * (l + 1) / 2;
        memset(extraCnt, 0, sizeof(extraCnt));
        int lim = isqrti(l);
        for (int v = 2; v <= lim; ++v) {
            long long lo = (long long)v * v;
            if (lo < 2) lo = 2;
            long long hi = (long long)(v + 1) * (v + 1) - 1;
            if (hi > l) hi = l;
            int cnt = (hi >= lo) ? (int)(hi - lo + 1) : 0;
            if (cnt == 0) continue;
            int w = v;
            while (w >= 2) {
                extraCnt[g[w]] += cnt;
                w = isqrti(w);
            }
        }
        int ev = 127;
        while (ev >= 0 && extraCnt[ev] == 0) --ev;
        long long saved = 0;
        int x = l, moves = k;
        while (moves > 0 && (x >= 2 || ev >= 0)) {
            int gp = (x >= 2) ? g[x] : -1;
            int ge = ev;
            if (gp >= ge) { saved += gp; --x; }
            else {
                saved += ge;
                if (--extraCnt[ev] == 0) { --ev; while (ev >= 0 && extraCnt[ev] == 0) --ev; }
            }
            --moves;
        }
        long long ans = total - saved;
        int pos = 0;
        if (ans == 0) buf[pos++] = '0';
        long long v = ans;
        while (v > 0) { buf[pos++] = char('0' + v % 10); v /= 10; }
        while (pos > 0) out.push_back(buf[--pos]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
