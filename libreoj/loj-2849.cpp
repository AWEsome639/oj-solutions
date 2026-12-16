#include <bits/stdc++.h>
using namespace std;

// ROI 2018 Day 2 "Robomarathon".
// Signal start: d(i,S) = distance from lane i to nearest horn; f_i=a_i+d(i,S).
//
// Best rank (p=1): S={i} is optimal, since for every S and j:
//   f_j(S)-f_i(S) >= a_j-a_i-|i-j|, so any j with a_j+|i-j|<a_i beats i under
//   every S; S={i} makes exactly those j beat i.
//   best_i = 1 + #{j<i: a_j-j < a_i-i} + #{j>i: a_j+j < a_i+i}.
//
// Worst rank (p=2): for d=d(i,S), adding all lanes at distance >= d from i
// never hurts, so S={k:|k-i|>=d}. The number of beaters is non-decreasing in d
// while both sides have a horn, and non-decreasing in d while only the farther
// side has one; hence only d=min(i-1,n-i) ("near") and d=max(i-1,n-i) ("far")
// matter.
//   far, left farther  : S={1}, beaters #{j: a_j+j < a_i+i}
//   far, right farther : S={n}, beaters #{j: a_j-j < a_i-i}
//   near, left farther (i>=i0, d=n-i, L=2i-n):
//       #{j in [L,i-1]: U_j<U_i} + #{j>i: V_j<V_i} + #{j<L: a_j < a_i+n-i}
//   near, right farther: mirror image:
//       #{j in [i+1,2i-1]: V_j<V_i} + #{j<i: U_j<U_i} + #{j>2i-1: a_j < a_i+i-1}
// where U_j=a_j+j, V_j=a_j-j.

struct Item { unsigned int k; int v; };

static void radixSort(vector<Item> &a) {
    int n = (int)a.size();
    if (n <= 1) return;
    static vector<Item> tmp;
    tmp.resize(n);
    for (int shift = 0; shift < 32; shift += 16) {
        static int cnt[65536];
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < n; i++) cnt[(a[i].k >> shift) & 65535u]++;
        int sum = 0;
        for (int i = 0; i < 65536; i++) { int c = cnt[i]; cnt[i] = sum; sum += c; }
        for (int i = 0; i < n; i++) tmp[cnt[(a[i].k >> shift) & 65535u]++] = a[i];
        a.swap(tmp);
    }
}

struct BIT {
    int n;
    int *t;
    void init(int n_, int *buf) { n = n_; t = buf; memset(t, 0, sizeof(int) * (n + 1)); }
    inline void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
    inline int sum(int i) const { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};

static int A[400005];
static int L1[400005], L2[400005], L3[400005];
static int R1[400005], R2[400005], R3[400005];
static int farPlus[400005], farMinus[400005];
static int bitBuf[400005];
static Item items[400005], queries[400005];

int main() {
    int n, p;
    if (scanf("%d %d", &n, &p) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &A[i]);
    int i0 = (n + 2) / 2;
    char buf[24];
    string out;
    out.reserve((size_t)n * 8);
    BIT bit;
    vector<Item> v(n);

    if (p == 1) {
        static int leftCnt[400005], rightCnt[400005];
        // j < i : V_j < V_i   (V = A-j, shifted non-negative)
        for (int j = 1; j <= n; j++) v[j - 1] = { (unsigned int)(A[j] - j + n + 1), j };
        radixSort(v);
        bit.init(n, bitBuf);
        for (int s = 0; s < n; ) {
            int e = s;
            while (e < n && v[e].k == v[s].k) e++;
            for (int t = s; t < e; t++) {
                int i = v[t].v;
                leftCnt[i] = bit.sum(i - 1);
            }
            for (int t = s; t < e; t++) bit.add(v[t].v, 1);
            s = e;
        }
        // j > i : U_j < U_i   (U = A+j)
        for (int j = 1; j <= n; j++) v[j - 1] = { (unsigned int)(A[j] + j), j };
        radixSort(v);
        bit.init(n, bitBuf);
        int active = 0;
        for (int s = 0; s < n; ) {
            int e = s;
            while (e < n && v[e].k == v[s].k) e++;
            for (int t = s; t < e; t++) {
                int i = v[t].v;
                rightCnt[i] = active - bit.sum(i);
            }
            for (int t = s; t < e; t++) bit.add(v[t].v, 1);
            active += e - s;
            s = e;
        }
        for (int i = 1; i <= n; i++) {
            int len = snprintf(buf, sizeof(buf), "%d\n", 1 + leftCnt[i] + rightCnt[i]);
            out.append(buf, len);
        }
    } else {
        for (int i = 1; i <= n; i++) { L1[i] = L2[i] = L3[i] = R1[i] = R2[i] = R3[i] = 0; }
        // ---- sweep U = A+j ----
        for (int j = 1; j <= n; j++) v[j - 1] = { (unsigned int)(A[j] + j), j };
        radixSort(v);
        bit.init(n, bitBuf);
        {
            int active = 0;
            for (int s = 0; s < n; ) {
                int e = s;
                while (e < n && v[e].k == v[s].k) e++;
                for (int t = s; t < e; t++) {
                    int i = v[t].v;
                    farPlus[i] = active;
                    if (i >= i0) L1[i] = bit.sum(i - 1) - bit.sum(2 * i - n - 1);
                    else R2[i] = bit.sum(i - 1);
                }
                for (int t = s; t < e; t++) bit.add(v[t].v, 1);
                active += e - s;
                s = e;
            }
        }
        // ---- sweep V = A-j ----
        for (int j = 1; j <= n; j++) v[j - 1] = { (unsigned int)(A[j] - j + n + 1), j };
        radixSort(v);
        bit.init(n, bitBuf);
        {
            int active = 0;
            for (int s = 0; s < n; ) {
                int e = s;
                while (e < n && v[e].k == v[s].k) e++;
                for (int t = s; t < e; t++) {
                    int i = v[t].v;
                    farMinus[i] = active;
                    if (i >= i0) L2[i] = active - bit.sum(i);
                    else R1[i] = bit.sum(2 * i - 1) - bit.sum(i);
                }
                for (int t = s; t < e; t++) bit.add(v[t].v, 1);
                active += e - s;
                s = e;
            }
        }
        // ---- sweep A for C parts ----
        for (int j = 1; j <= n; j++) v[j - 1] = { (unsigned int)A[j], j };
        radixSort(v);
        {
            vector<Item> qv(n);
            for (int i = 1; i <= n; i++) {
                unsigned th = (i >= i0) ? (unsigned)(A[i] + n - i) : (unsigned)(A[i] + i - 1);
                qv[i - 1] = { th, i };
            }
            radixSort(qv);
            bit.init(n, bitBuf);
            int ptr = 0, active = 0;
            for (int q = 0; q < n; q++) {
                unsigned th = qv[q].k;
                int i = qv[q].v;
                while (ptr < n && v[ptr].k < th) { bit.add(v[ptr].v, 1); ptr++; active++; }
                if (i >= i0) L3[i] = bit.sum(2 * i - n - 1);
                else R3[i] = active - bit.sum(2 * i - 1);
            }
        }
        for (int i = 1; i <= n; i++) {
            int near, cand;
            if (i >= i0) near = L1[i] + L2[i] + L3[i];
            else near = R1[i] + R2[i] + R3[i];
            if (i - 1 > n - i) cand = max(near, farPlus[i]);
            else if (i - 1 < n - i) cand = max(near, farMinus[i]);
            else cand = near;
            int len = snprintf(buf, sizeof(buf), "%d\n", cand + 1);
            out.append(buf, len);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
