// UOJ 669 【UNR #5】排名预测   standard IO
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static int n;
static vector<int> a, fa_, sz;
static vector<vector<int> > ch;

// p[1..n] = rank of node, 1-indexed; valid ddm order == DFS preorder
static bool isPreorder(const vector<int>& p) {
    if (p[1] != 1) return false;
    vector<int> lo(n + 1), hi(n + 1), s(n + 1);
    for (int v = 1; v <= n; v++) { lo[v] = p[v]; hi[v] = p[v]; s[v] = 1; }
    for (int v = n; v >= 2; v--) {
        int f = fa_[v];
        s[f] += s[v];
        if (lo[v] < lo[f]) lo[f] = lo[v];
        if (hi[v] > hi[f]) hi[f] = hi[v];
    }
    for (int v = 1; v <= n; v++) {
        if (hi[v] - lo[v] + 1 != s[v]) return false;   // subtree occupies a contiguous block
        if (lo[v] != p[v]) return false;               // v itself comes first
    }
    return true;
}

// ---------- exact brute force for small n (reverse reachability BFS) ----------
static unsigned long long enc(const vector<int>& b) {   // b is 1-indexed, values 1..n
    unsigned long long r = 0;
    for (int i = 1; i <= n; i++) r |= ((unsigned long long)(b[i] - 1)) << (4 * (i - 1));
    return r;
}
static void dec(unsigned long long s, vector<int>& b) {
    for (int i = 1; i <= n; i++) b[i] = (int)((s >> (4 * (i - 1))) & 15ULL) + 1;
}

static bool bruteSolve() {  // n <= 9 only, returns p found in a
    vector<int> b(n + 1);
    for (int i = 1; i <= n; i++) b[i] = a[i];
    vector<unsigned long long> cur, all, nxt;
    cur.push_back(enc(b));
    all = cur;
    while (!cur.empty()) {
        nxt.clear();
        for (size_t id = 0; id < cur.size(); id++) {
            dec(cur[id], b);
            if (isPreorder(b)) {  // b is the permutation we need to output as p
                printf("%d", b[1]);
                for (int i = 2; i <= n; i++) printf(" %d", b[i]);
                printf("\n");
                return true;
            }
            for (int x = 2; x <= n; x++) {
                int f = fa_[x];
                if (b[f] > b[x]) {
                    swap(b[f], b[x]);
                    nxt.push_back(enc(b));
                    swap(b[f], b[x]);
                }
            }
        }
        sort(nxt.begin(), nxt.end());
        nxt.erase(unique(nxt.begin(), nxt.end()), nxt.end());
        vector<unsigned long long> merged;
        merged.reserve(nxt.size());
        set_difference(nxt.begin(), nxt.end(), all.begin(), all.end(), back_inserter(merged));
        sort(all.begin(), all.end());
        all.insert(all.end(), merged.begin(), merged.end());
        sort(all.begin(), all.end());
        all.erase(unique(all.begin(), all.end()), all.end());
        cur.swap(merged);
    }
    return false;
}

int main() {
    int tp = 0;
    if (scanf("%d", &tp) != 1) return 0;
    if (scanf("%d", &n) != 1) return 0;
    if (n < 1) { printf("-1\n"); return 0; }
    a.assign(n + 1, 0); fa_.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("-1\n"); return 0; }
    }
    fa_[1] = 0;
    for (int i = 2; i <= n; i++) {
        if (scanf("%d", &fa_[i]) != 1) { printf("-1\n"); return 0; }
    }
    for (int i = 1; i <= n; i++) if (a[i] < 1 || a[i] > n) { printf("-1\n"); return 0; }

    if (n <= 9) {
        if (!bruteSolve()) printf("-1\n");
        return 0;
    }
    // ---- n > 9: sound-but-incomplete heuristic (only outputs p when a legal swap chain was found) ----
    {
        ch.assign(n + 1, vector<int>());
        int maxdeg = 0;
        for (int v = 2; v <= n; v++) ch[fa_[v]].push_back(v);
        for (int v = 1; v <= n; v++) if ((int)ch[v].size() > maxdeg) maxdeg = (int)ch[v].size();
        if (maxdeg <= 1) {  // a chain: identity is a ddm order and every permutation is reachable from it
            printf("1");
            for (int i = 2; i <= n; i++) printf(" %d", i);
            printf("\n");
            return 0;
        }
        vector<int> b(a);
        b[0] = 0;
        vector<int> work;
        work.reserve(4 * n + 16);
        for (int v = 2; v <= n; v++) work.push_back(v);
        long long budget = 4000000LL + 40LL * n, swaps = 0;
        bool blew = false;
        while (!work.empty()) {
            int x = work.back(); work.pop_back();
            if (x < 2 || x > n) continue;
            int f = fa_[x];
            if (b[f] > b[x]) {
                swap(b[f], b[x]);
                if (++swaps > budget) { blew = true; break; }
                work.push_back(x);
                work.push_back(f);
                for (size_t k = 0; k < ch[x].size(); k++) work.push_back(ch[x][k]);
                for (size_t k = 0; k < ch[f].size(); k++) work.push_back(ch[f][k]);
            }
        }
        if (!blew && isPreorder(b)) {
            printf("%d", b[1]);
            for (int i = 2; i <= n; i++) printf(" %d", b[i]);
            printf("\n");
            return 0;
        }
        printf("-1\n");
        return 0;
    }
}
