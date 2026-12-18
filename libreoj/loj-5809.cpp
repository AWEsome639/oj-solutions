#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000000 + 5;
static int head_[MAXN], to_[2*MAXN], nxt_[2*MAXN], ecnt_;
static int deg_[MAXN], peel_[MAXN], que_[MAXN];
static int arr_[MAXN], av_[MAXN], en1_[MAXN], en2_[MAXN];
static int chain_[MAXN], pref_[MAXN];
static int cntTime_[MAXN], leq_[MAXN];

static inline void addEdge(int u, int v) {
    to_[++ecnt_] = v; nxt_[ecnt_] = head_[u]; head_[u] = ecnt_;
}

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    FastScanner(): idx(0), size(0) {}
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }
    bool nextInt(int &out) {
        char c;
        do { c = getChar(); if (!c) return false; } while (c <= ' ');
        int neg = 0;
        if (c == '-') { neg = 1; c = getChar(); }
        int val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = getChar(); }
        out = neg ? -val : val;
        return true;
    }
};

int n_, k_, maxT_;

static inline bool check(int R) {
    if (R >= maxT_) return true;
    int loIdx = leq_[R];
    int cntP = n_ - loIdx;
    if (cntP <= k_) return true;
    if ((long long)cntP - 2LL * R > (long long)k_) return false;

    // compute eligibility values av for vertices with peel > R
    for (int idx = loIdx; idx < n_; ++idx) {
        int v = arr_[idx];
        int dP = 0, maxOut = 0;
        for (int e = head_[v]; e; e = nxt_[e]) {
            int q = to_[e];
            int tq = peel_[q];
            if (tq > R) ++dP;
            else if (tq > maxOut) maxOut = tq;
        }
        if (dP == 2 && maxOut < R) av_[v] = R - 1 - maxOut;
        else av_[v] = -1;
    }
    // gather eligible neighbors for eligible vertices
    for (int idx = loIdx; idx < n_; ++idx) {
        int v = arr_[idx];
        if (av_[v] < 0) continue;
        int e1 = -1, e2 = -1;
        for (int e = head_[v]; e; e = nxt_[e]) {
            int q = to_[e];
            if (peel_[q] > R && av_[q] >= 0) {
                if (e1 == -1) e1 = q;
                else e2 = q;
            }
        }
        en1_[v] = e1; en2_[v] = e2;
    }
    int maxGap = 0;
    for (int idx = loIdx; idx < n_; ++idx) {
        int v = arr_[idx];
        if (av_[v] < 0) continue;
        if (en2_[v] != -1) continue; // not an endpoint (or already visited: check en1)
        if (en1_[v] == -2) continue;
        int len = 0;
        int cur = v, prev = -1;
        while (cur != -1 && en1_[cur] != -2) {
            int nxt;
            if (en1_[cur] == prev) nxt = en2_[cur];
            else nxt = en1_[cur];
            en1_[cur] = -2;
            chain_[len++] = cur;
            prev = cur; cur = nxt;
        }
        if (len > 0) {
            pref_[0] = 1;
            if (maxGap < 1) maxGap = 1;
            for (int i = 1; i < len; ++i) {
                int a = av_[chain_[i]];
                int pv = pref_[i-1];
                pref_[i] = (a < pv ? a : pv) + 1;
            }
            int right = 1;
            for (int i = len - 2; i >= 0; --i) {
                int cand = pref_[i] + right;
                if (cand > maxGap) maxGap = cand;
                int a = av_[chain_[i]];
                right = (a < right ? a : right) + 1;
            }
        }
    }
    return cntP - maxGap <= k_;
}

int main() {
    // file IO
    if (!freopen("hub.in", "r", stdin)) return 0;
    if (!freopen("hub.out", "w", stdout)) return 0;
    FastScanner fs;
    int c, T;
    if (!fs.nextInt(c)) return 0;
    fs.nextInt(T);
    string out;
    for (int tc = 0; tc < T; ++tc) {
        fs.nextInt(n_); fs.nextInt(k_);
        ecnt_ = 0;
        for (int i = 1; i <= n_; ++i) { head_[i] = 0; deg_[i] = 0; peel_[i] = 0; }
        for (int i = 1; i < n_; ++i) {
            int u, v; fs.nextInt(u); fs.nextInt(v);
            addEdge(u, v); addEdge(v, u);
            deg_[u]++; deg_[v]++;
        }
        // peel leaves
        int qh = 0, qt = 0;
        for (int i = 1; i <= n_; ++i) {
            if (deg_[i] <= 1) { peel_[i] = 1; que_[qt++] = i; }
        }
        int maxT = 1;
        while (qh < qt) {
            int u = que_[qh++];
            int tu = peel_[u];
            if (tu > maxT) maxT = tu;
            for (int e = head_[u]; e; e = nxt_[e]) {
                int v = to_[e];
                if (peel_[v] == 0) {
                    --deg_[v];
                    if (deg_[v] == 1) {
                        peel_[v] = tu + 1;
                        que_[qt++] = v;
                    }
                }
            }
        }
        maxT_ = maxT;
        int ans;
        if (k_ >= n_) {
            ans = 0;
        } else {
            // counting sort by peel time ascending
            for (int i = 0; i <= maxT + 1; ++i) cntTime_[i] = 0;
            for (int i = 1; i <= n_; ++i) cntTime_[peel_[i]]++;
            leq_[0] = cntTime_[0];
            for (int i = 1; i <= maxT + 1; ++i) leq_[i] = leq_[i-1] + cntTime_[i];
            // leq[x] = number of vertices with peel <= x
            static int pos_[MAXN];
            for (int i = 1; i <= maxT; ++i) pos_[i] = leq_[i-1];
            for (int i = 1; i <= n_; ++i) arr_[pos_[peel_[i]]++] = i;
            int lo = 0, hi = maxT_;
            // lo=0 infeasible since k<n; hi=maxT feasible (P empty)
            while (hi - lo > 1) {
                int mid = (lo + hi) >> 1;
                if (check(mid)) hi = mid; else lo = mid;
            }
            ans = hi;
        }
        char buf[32];
        int len = snprintf(buf, sizeof(buf), "%d\n", ans);
        out.append(buf, len);
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
