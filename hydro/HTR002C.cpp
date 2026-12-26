#include <bits/stdc++.h>
using namespace std;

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

int main() {
    int n = readInt(), q = readInt();
    if (n <= 0) return 0;
    vector<int> a(n + 1);
    vector<int> freq(n + 1, 0);
    for (int i = 1; i <= n; i++) { a[i] = readInt(); if (a[i] >= 1 && a[i] <= n) freq[a[i]]++; }
    int N = n - 1;
    vector<int> qL(q, 0), qTarget(q, 0), qLstart(q, 0), nextQ(q, -1), headQ(N + 1, -1);
    vector<char> ans(q, 0);
    for (int i = 0; i < q; i++) {
        int s = readInt(), l = readInt(), r = readInt();
        int L = r - l;
        int target = s - a[l];
        if (L == 0) {
            ans[i] = (target >= 1 && target <= n && freq[target] > 0) ? 1 : 0;
        } else {
            qL[i] = L;
            qTarget[i] = target;
            qLstart[i] = l;
            nextQ[i] = headQ[L];
            headQ[L] = i;
        }
    }
    // Build S = d + sentinel + (-d), length M = 2N+1
    int M = 2 * N + 1;
    vector<int> S(M);
    int offset = N + 1;
    for (int i = 1; i <= N; i++) {
        int di = a[i + 1] - a[i];
        S[i - 1] = di + offset;
        S[N + i] = -di + offset;
    }
    S[N] = 0; // unique sentinel
    // Suffix array doubling
    vector<int> sa(M), rnk(M), tmp(M), y(M);
    int sigma = 2 * N + 2;
    vector<int> cnt(max(M, sigma) + 2, 0);
    for (int i = 0; i < M; i++) cnt[S[i]]++;
    for (int i = 1; i < sigma; i++) cnt[i] += cnt[i - 1];
    for (int i = M - 1; i >= 0; i--) sa[--cnt[S[i]]] = i;
    int classes = 1;
    rnk[sa[0]] = 0;
    for (int i = 1; i < M; i++) {
        if (S[sa[i]] != S[sa[i - 1]]) classes++;
        rnk[sa[i]] = classes - 1;
    }
    for (int len = 1; len < M && classes < M; len <<= 1) {
        int p = 0;
        for (int i = M - len; i < M; i++) y[p++] = i;
        for (int i = 0; i < M; i++) if (sa[i] >= len) y[p++] = sa[i] - len;
        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < M; i++) cnt[rnk[y[i]]]++;
        for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
        for (int i = M - 1; i >= 0; i--) sa[--cnt[rnk[y[i]]]] = y[i];
        tmp[sa[0]] = 0;
        int nc = 1;
        for (int i = 1; i < M; i++) {
            int cur = sa[i], prev = sa[i - 1];
            int c2 = cur + len < M ? rnk[cur + len] : -1;
            int p2 = prev + len < M ? rnk[prev + len] : -1;
            if (rnk[cur] != rnk[prev] || c2 != p2) nc++;
            tmp[cur] = nc - 1;
        }
        rnk.swap(tmp);
        classes = nc;
    }
    // LCP Kasai
    vector<int> lcp(M, 0);
    int h = 0;
    for (int i = 0; i < M; i++) {
        int r = rnk[i];
        if (r == 0) { h = 0; continue; }
        int j = sa[r - 1];
        while (i + h < M && j + h < M && S[i + h] == S[j + h]) h++;
        lcp[r] = h;
        if (h > 0) h--;
    }
    // bucket edges by min(lcp, N)
    vector<int> headE(N + 1, -1), nextE(M, -1);
    for (int i = 1; i < M; i++) {
        int w = lcp[i] > N ? N : lcp[i];
        if (w > 0) {
            nextE[i] = headE[w];
            headE[w] = i;
        }
    }
    // positions grouped by a[b] (b=1..N)
    vector<vector<int> > posByVal(n + 1);
    for (int b = 1; b <= N; b++) posByVal[a[b]].push_back(rnk[b - 1]);
    for (int v = 1; v <= n; v++) if (!posByVal[v].empty()) sort(posByVal[v].begin(), posByVal[v].end());
    // DSU
    vector<int> dsu(M), cLo(M), cHi(M);
    for (int i = 0; i < M; i++) { dsu[i] = i; cLo[i] = cHi[i] = i; }
    function<int(int)> findf = [&](int x) {
        int r = x;
        while (dsu[r] != r) r = dsu[r];
        while (dsu[x] != r) { int p = dsu[x]; dsu[x] = r; x = p; }
        return r;
    };
    for (int L = N; L >= 1; L--) {
        for (int e = headE[L]; e != -1; e = nextE[e]) {
            int ra = findf(e - 1), rb = findf(e);
            if (ra != rb) {
                if (cLo[ra] < cLo[rb]) { dsu[rb] = ra; if (cHi[rb] > cHi[ra]) cHi[ra] = cHi[rb]; }
                else { dsu[ra] = rb; if (cLo[ra] < cLo[rb]) cLo[rb] = cLo[ra]; if (cHi[ra] > cHi[rb]) cHi[rb] = cHi[ra]; }
            }
        }
        for (int qi = headQ[L]; qi != -1; qi = nextQ[qi]) {
            int target = qTarget[qi];
            if (target < 1 || target > n || posByVal[target].empty()) { ans[qi] = 0; continue; }
            int posP = N + qLstart[qi];
            int rk = rnk[posP];
            int root = findf(rk);
            int lo = cLo[root], hi = cHi[root];
            const vector<int>& vec = posByVal[target];
            vector<int>::const_iterator it = lower_bound(vec.begin(), vec.end(), lo);
            ans[qi] = (it != vec.end() && *it <= hi) ? 1 : 0;
        }
    }
    string out;
    out.reserve((size_t)q * 4);
    for (int i = 0; i < q; i++) {
        if (ans[i]) out += "Yes\n"; else out += "No\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
