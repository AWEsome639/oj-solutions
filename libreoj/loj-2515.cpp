#include <bits/stdc++.h>
using namespace std;

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSZ, stdin); ipos = 0; if (ilen <= 0) return EOF; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c; do { c = gc(); } while (c <= ' ' && c != EOF);
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = readInt();
    vector<int> a(n + 1), cnt(n + 2, 0);
    for (int i = 1; i <= n; i++) { a[i] = readInt(); cnt[a[i]]++; }
    for (int i = n; i >= 1; i--) cnt[i] += cnt[i + 1];
    vector<int> c(n + 1);
    for (int i = 1; i <= n; i++) c[cnt[a[i]]--] = i;
    vector<int> b(n + 2, 0);
    for (int i = 1; i <= n; i++) b[i] = a[c[i]];

    vector<int> f(n + 2, -1), g(n + 2, 0), w(n + 2, -1);
    vector<int> head0(n + 2, -1), nxt0(n + 2, -1);
    vector<int> head1(n + 2, -1), nxt1(n + 2, -1);
    vector<int> heap(n + 2);
    int hs = 0;
    f[0] = 0; g[0] = 0;

    auto better = [&](int x, int y) -> bool {
        if (f[x] != f[y]) return f[x] > f[y];
        return g[x] < g[y];
    };
    auto heapPush = [&](int x) {
        int i = ++hs; heap[i] = x;
        while (i > 1 && better(heap[i], heap[i >> 1])) {
            int tmp = heap[i]; heap[i] = heap[i >> 1]; heap[i >> 1] = tmp; i >>= 1;
        }
    };
    auto heapPop = [&]() {
        heap[1] = heap[hs--];
        int i = 1;
        while (true) {
            int j = 0, t = heap[i];
            if ((i << 1) <= hs && better(heap[i << 1], t)) { t = heap[i << 1]; j = i << 1; }
            if ((i << 1 | 1) <= hs && better(heap[i << 1 | 1], t)) { t = heap[i << 1 | 1]; j = i << 1 | 1; }
            if (!j) break;
            int tmp = heap[i]; heap[i] = heap[j]; heap[j] = tmp; i = j;
        }
    };
    int best = -1;
    auto up = [&](int y) {
        if (best < 0) { best = y; return; }
        if (f[y] > f[best] || (f[y] == f[best] && y > best)) best = y;
    };
    auto add1 = [&](int x) {
        heapPush(x);
        int y = x + g[x];
        if (y <= n) { nxt1[x] = head1[y]; head1[y] = x; }
    };
    auto add0 = [&](int x) {
        int y = x + b[x + 1];
        if (y > n) return;
        nxt0[x] = head0[y]; head0[y] = x;
    };

    add0(0);
    for (int i = 1; i <= n; i++) {
        for (int j = head0[i]; j != -1; j = nxt0[j]) {
            if (g[j] + j <= i) up(j);
            else add1(j);
        }
        for (int j = head1[i]; j != -1; j = nxt1[j]) up(j);
        if (best >= 0) {
            int y = best, z = max(g[y], i - y);
            if (f[y] + 1 > f[i]) { f[i] = f[y] + 1; g[i] = z; w[i] = y; }
            else if (f[y] + 1 == f[i] && z < g[i]) { g[i] = z; w[i] = y; }
        }
        while (hs > 0) {
            int j = heap[1];
            if (g[j] + j > i) {
                int z = max(g[j], i - j);
                if (f[j] + 1 > f[i]) { f[i] = f[j] + 1; g[i] = z; w[i] = j; }
                else if (f[j] + 1 == f[i] && z < g[i]) { g[i] = z; w[i] = j; }
                break;
            }
            heapPop();
        }
        if (f[i] > 0) add0(i);
    }

    // output
    string out;
    out.reserve((size_t)n * 8 + 32);
    auto appendInt = [&](int x) {
        char buf[16]; int l = 0;
        if (x == 0) buf[l++] = '0';
        while (x > 0) { buf[l++] = char('0' + x % 10); x /= 10; }
        while (l--) out.push_back(buf[l]);
    };
    appendInt(f[n]); out.push_back('\n');
    for (int cur = n; cur > 0; ) {
        int j = w[cur];
        appendInt(cur - j);
        for (int i = j + 1; i <= cur; i++) { out.push_back(' '); appendInt(c[i]); }
        out.push_back('\n');
        cur = j;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
