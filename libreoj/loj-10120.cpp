// LOJ 10120 「一本通 4.2 例 2」最敏捷的机器人
// 单调队列求每个长度 k 窗口的最大值和最小值，按 "最大值 最小值" 输出。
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
    int n = (int)tn, k = (int)tk;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) rd(a[i]);

    vector<int> dqMax(n), dqMin(n);
    int hMax = 0, tMax = 0, hMin = 0, tMin = 0;
    for (int i = 0; i < n; i++) {
        while (tMax > hMax && a[dqMax[tMax - 1]] <= a[i]) tMax--;
        dqMax[tMax++] = i;
        while (dqMax[hMax] <= i - k) hMax++;

        while (tMin > hMin && a[dqMin[tMin - 1]] >= a[i]) tMin--;
        dqMin[tMin++] = i;
        while (dqMin[hMin] <= i - k) hMin++;

        if (i >= k - 1) {
            wn(a[dqMax[hMax]]);
            wc(' ');
            wn(a[dqMin[hMin]]);
            wc('\n');
        }
    }
    if (opos) fwrite(ob, 1, opos, stdout);
    return 0;
}
