#include <bits/stdc++.h>
using namespace std;
static const int N = 100000 + 5;
static const int BATCH = 34000;

struct Que { int l, r, num; };
static Que q[BATCH * 3 + 5];
static bitset<N> ansBits[BATCH + 5];
static bitset<N> curBits;
static int a[N], cntSlot[N], sumLen[BATCH + 5];
static int n, m, tot = 0;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static int readInt() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    char c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}
static inline void addVal(int x) {
    curBits[x - cntSlot[x]] = 1;
    cntSlot[x]++;
}
static inline void delVal(int x) {
    cntSlot[x]--;
    curBits[x - cntSlot[x]] = 0;
}

static void solveBatch(string& out) {
    if (tot >= m) return;
    int num = 0;
    for (int i = 1; i <= BATCH && tot < m; i++) {
        ++tot;
        sumLen[i] = 0;
        for (int k = 0; k < 3; k++) {
            int l = readInt(), r = readInt();
            q[++num].l = l; q[num].r = r; q[num].num = i;
            sumLen[i] += r - l + 1;
        }
        ansBits[i].set();
    }
    int batchCnt = num / 3;
    int step = (int)sqrt((double)num) + 1;
    sort(q + 1, q + num + 1, [](const Que& x, const Que& y) { return x.l < y.l; });
    for (int i = 1; i <= num; i += step) {
        int r = min(i + step - 1, num);
        sort(q + i, q + r + 1, [](const Que& x, const Que& y) { return x.r > y.r; });
    }
    curBits.reset();
    int L = 1, R = 0;
    for (int i = 1; i <= num; i++) {
        int l = q[i].l, r = q[i].r;
        if (R < l || L > r) {
            for (int j = L; j <= R; j++) delVal(a[j]);
            L = l; R = r;
            for (int j = L; j <= R; j++) addVal(a[j]);
        } else {
            while (R < r) addVal(a[++R]);
            while (R > r) delVal(a[R--]);
            while (L < l) delVal(a[L++]);
            while (L > l) addVal(a[--L]);
        }
        ansBits[q[i].num] &= curBits;
    }
    for (int j = L; j <= R; j++) delVal(a[j]);
    char buf[32];
    for (int i = 1; i <= batchCnt; i++) {
        int res = sumLen[i] - 3 * (int)ansBits[i].count();
        int len = snprintf(buf, sizeof(buf), "%d\n", res);
        out.append(buf, len);
    }
}

int main() {
    n = readInt();
    m = readInt();
    if (n <= 0) return 0;
    vector<pair<int, int> > h(n);
    for (int i = 1; i <= n; i++) {
        int x = readInt();
        h[i - 1] = make_pair(x, i);
    }
    sort(h.begin(), h.end());
    int s = 0;
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && h[j].first == h[i].first) j++;
        s += j - i;
        for (int k = i; k < j; k++) a[h[k].second] = s;
        i = j;
    }
    string out;
    out.reserve((size_t)m * 8);
    while (tot < m) solveBatch(out);
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
