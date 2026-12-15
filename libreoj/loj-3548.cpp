#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int readInt() {
    char c;
    do {
        if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return 0; }
        c = ibuf[ipos++];
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) break; }
        c = ibuf[ipos++];
    }
    return x;
}

static char obuf[1 << 20];
static size_t opos = 0;
static inline void flushOut() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void putChar(char c) {
    if (opos == sizeof(obuf)) flushOut();
    obuf[opos++] = c;
}
static inline void writeInt(int x) {
    char tmp[16]; int t = 0;
    if (x == 0) { putChar('0'); return; }
    while (x > 0) { tmp[t++] = char('0' + x % 10); x /= 10; }
    while (t > 0) putChar(tmp[--t]);
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = readInt();

    // f[i] = length of LIS ending at i
    vector<int> f(n + 1, 0), tails;
    tails.reserve(n);
    int L = 0;
    for (int i = 1; i <= n; ++i) {
        int pos = int(lower_bound(tails.begin(), tails.end(), a[i]) - tails.begin());
        f[i] = pos + 1;
        if (pos == (int)tails.size()) tails.push_back(a[i]);
        else tails[pos] = a[i];
        if (f[i] > L) L = f[i];
    }

    // group indices by layer, preserving increasing index order
    vector<int> cntLayer(L + 2, 0), start(L + 2, 0), ptr(L + 2, 0), endp(L + 2, 0);
    for (int i = 1; i <= n; ++i) cntLayer[f[i]]++;
    int acc = 0;
    for (int k = 1; k <= L; ++k) {
        start[k] = acc;
        acc += cntLayer[k];
        endp[k] = acc;
    }
    vector<int> q(n);
    for (int k = 1; k <= L; ++k) ptr[k] = start[k];
    for (int i = 1; i <= n; ++i) q[ptr[f[i]]++] = i;
    for (int k = 1; k <= L; ++k) ptr[k] = start[k];

    vector<int> cur;
    cur.reserve(L);
    vector<int> out;
    out.reserve(n);
    int ansCount = 0;

    while (ptr[1] < endp[1]) {
        cur.clear();
        int first = q[ptr[1]++];
        cur.push_back(first);
        int now = 1;
        int prex = first;
        int prey = a[first];
        bool dead = false;
        while (now < L) {
            int &p = ptr[now + 1];
            while (p < endp[now + 1] && q[p] <= prex) p++;
            if (p >= endp[now + 1]) { dead = true; break; }
            int cand = q[p];
            if (a[cand] <= prey) {
                // backtrack: drop current element at layer now
                now--;
                cur.pop_back();
                if (now == 0) {
                    // will restart from next layer-1 element in outer loop
                    dead = true;
                    break;
                }
                prex = cur.back();
                prey = a[prex];
            } else {
                prex = cand;
                prey = a[cand];
                cur.push_back(cand);
                ptr[now + 1]++;
                now++;
            }
        }
        if (!dead && now == L) {
            ++ansCount;
            for (int x : cur) out.push_back(x);
        }
    }

    writeInt(ansCount); putChar(' '); writeInt(L); putChar('\n');
    size_t at = 0;
    for (int k = 0; k < ansCount; ++k) {
        for (int j = 0; j < L; ++j) {
            if (j) putChar(' ');
            writeInt(out[at++]);
        }
        putChar('\n');
    }
    flushOut();
    return 0;
}
