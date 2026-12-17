#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 25];
static int ipos_, ilen_;
static inline long long readLL() {
    if (ipos_ >= ilen_) {
        ilen_ = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos_ = 0;
        if (ilen_ <= 0) return -1;
    }
    while (ipos_ < ilen_ && (ibuf[ipos_] < '0' || ibuf[ipos_] > '9')) ipos_++;
    long long x = 0;
    while (ipos_ < ilen_ && ibuf[ipos_] >= '0' && ibuf[ipos_] <= '9') { x = x * 10 + (ibuf[ipos_] - '0'); ipos_++; }
    return x;
}

int main() {
    int n = (int)readLL();
    int k = (int)readLL();
    long long m = readLL();
    if (n <= 0 || k <= 0 || k >= n) return 0;
    vector<long long> p(n + 1);
    for (int i = 1; i <= n; i++) p[i] = readLL();

    vector<int> nxt(n + 1);

    // For each i: k-th nearest other rock; ties (same distance on both sides) pick the left one.
    for (int i = 1; i <= n; i++) {
        int Lmax = i - 1, Rmax = n - i;
        int lo = max(0, k - Rmax), hi = min(k, Lmax);
        // first a in [lo,hi] with A(a) >= B(k-a); A(a)=p[i]-p[i-a] (a>0), A(0)=0; B likewise.
        int l = lo, r = hi + 1;
        long long pi = p[i];
        while (l < r) {
            int mid = (l + r) >> 1;
            long long A = (mid == 0) ? 0 : pi - p[i - mid];
            int b = k - mid;
            long long B = (b == 0) ? 0 : p[i + b] - pi;
            if (A >= B) r = mid; else l = mid + 1;
        }
        int a1 = l;
        long long INF = LLONG_MAX;
        long long DL = INF, DR = INF;
        if (a1 <= hi) DL = (a1 == 0) ? 0 : pi - p[i - a1];
        int b2 = k - a1 + 1;
        if (a1 - 1 >= lo) DR = (b2 == 0) ? 0 : p[i + b2] - pi;
        if (DL <= DR) nxt[i] = i - a1;
        else nxt[i] = i + b2;
    }

    vector<int> ans(n + 1);

    if (m < (long long)n) {
        // binary exponentiation of the function using O(n) memory
        vector<int> cur(n + 1), base(n + 1), tmp(n + 1);
        for (int i = 1; i <= n; i++) { cur[i] = i; base[i] = nxt[i]; }
        long long mm = m;
        while (mm > 0) {
            if (mm & 1LL) {
                for (int i = 1; i <= n; i++) cur[i] = base[cur[i]];
            }
            mm >>= 1;
            if (!mm) break;
            for (int i = 1; i <= n; i++) tmp[i] = base[base[i]];
            base.swap(tmp);
        }
        for (int i = 1; i <= n; i++) ans[i] = cur[i];
    } else {
        // functional graph: O(n) memory and time
        vector<int> indeg(n + 1, 0), order(n + 1), inv(n + 1, 0), que(n + 1);
        for (int i = 1; i <= n; i++) indeg[nxt[i]]++;
        int head = 0, tail = 0;
        for (int i = 1; i <= n; i++) if (indeg[i] == 0) que[tail++] = i;
        int cnt = 0;
        while (head < tail) {
            int u = que[head++];
            order[cnt++] = u;
            int v = nxt[u];
            if (--indeg[v] == 0) que[tail++] = v;
        }
        vector<int> cyc;
        for (int i = 1; i <= n; i++) {
            if (indeg[i] > 0) {
                cyc.clear();
                int u = i;
                do { cyc.push_back(u); indeg[u] = 0; u = nxt[u]; } while (u != i);
                int len = (int)cyc.size();
                int sh = (int)(m % len);
                for (int pos = 0; pos < len; pos++) {
                    int v = cyc[pos];
                    ans[v] = cyc[(pos + sh) % len];
                    inv[cyc[(pos + 1) % len]] = v;
                }
            }
        }
        for (int idx = cnt - 1; idx >= 0; idx--) {
            int u = order[idx];
            int v = nxt[u];
            ans[u] = inv[ans[v]];
        }
    }

    string out;
    out.reserve((size_t)n * 8 + 2);
    char tb[16];
    for (int i = 1; i <= n; i++) {
        int x = ans[i], len = 0;
        if (x == 0) tb[len++] = '0';
        while (x > 0) { tb[len++] = (char)('0' + x % 10); x /= 10; }
        while (len > 0) out.push_back(tb[--len]);
        out.push_back(i == n ? '\n' : ' ');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
