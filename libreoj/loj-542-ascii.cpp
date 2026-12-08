// LOJ 542 LibreOJ NOIP Round #1
//  c = k k-1 "" + 1 ""
//  = n-(k-1)k  0 (mod k) 1  n   a_1a_n  k
//  k  k  1  n
// (A)  (B)  j  k- k-j
#include <bits/stdc++.h>
using namespace std;
int n, k;
vector<int> a;
bool okf(int i) { return a[i] % k == 0; }

bool attemptA(vector<vector<int>>& groups) {
    vector<char> used(n, 0);
    groups.clear();
    int need = k - 1, p = 1;
    while (need > 0) {
        int s = -1;
        for (int i = p; i <= n - 2; i++)
            if (!used[i] && okf(i)) { s = i; break; }
        if (s < 0) return false;
        int e = -1, between = 0;
        for (int i = s + 1; i <= n - 2; i++) {
            if (used[i]) continue;
            if (okf(i) && between >= k - 2) { e = i; break; }
            between++;
        }
        if (e < 0) return false;
        vector<int> g; g.push_back(s);
        int cnt = 0;
        for (int i = s + 1; i < e && cnt < k - 2; i++)
            if (!used[i]) { g.push_back(i); used[i] = 1; cnt++; }
        g.push_back(e);
        used[s] = used[e] = 1;
        sort(g.begin(), g.end());
        groups.push_back(g);
        need--; p = e + 1;
    }
    vector<int> big;
    for (int i = 0; i < n; i++) if (!used[i]) big.push_back(i);
    if ((int)big.size() % k || big.empty() || !okf(big[0]) || !okf(big.back())) return false;
    groups.push_back(big);
    return true;
}

bool attemptB(vector<vector<int>>& groups) {
    // :  j  =  j  k-(g[j]) =  k-j  k-
    vector<int> g;
    for (int i = 0; i < n; i++) if (okf(i)) g.push_back(i);
    int m = (int)g.size();
    if (m < 2 * k) return false;
    groups.assign(k, {});
    vector<char> used(n, 0);
    for (int j = 0; j < k; j++) {
        int s = g[j], e = g[m - k + j];
        if (s >= e) return false;
        groups[j].push_back(s); groups[j].push_back(e);
        used[s] = used[e] = 1;
    }
    //  k-1  k-2
    for (int j = 0; j < k - 1; j++) {
        int s = g[j], e = g[m - k + j], cnt = 0;
        for (int i = s + 1; i < e && cnt < k - 2; i++)
            if (!used[i]) { groups[j].push_back(i); used[i] = 1; cnt++; }
        if (cnt < k - 2) return false;
    }
    vector<int> big;
    for (int i = 0; i < n; i++) if (!used[i]) big.push_back(i);
    if (big.empty() || !okf(big[0]) || !okf(big.back()) || (int)big.size() % k) return false;
    groups.push_back(big);
    for (auto& gr : groups) {
        sort(gr.begin(), gr.end());
        if ((int)gr.size() % k || !okf(gr[0]) || !okf(gr.back())) return false;
    }
    return true;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    a.resize(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    bool basic = (n % k == 0) && okf(0) && okf(n - 1);
    vector<vector<int>> groups;
    bool ok = false;
    if (basic) ok = attemptA(groups);
    if (!ok && basic) ok = attemptB(groups);
    if (ok) {
        //
        vector<int> cnt(n, 0);
        for (auto& gr : groups) {
            if ((int)gr.size() % k || gr.empty() || !okf(gr[0]) || !okf(gr.back())) { ok = false; break; }
            for (int x : gr) { if (x < 0 || x >= n) { ok = false; break; } cnt[x]++; }
        }
        for (int i = 0; i < n && ok; i++) if (cnt[i] != 1) ok = false;
        if ((int)groups.size() % k) ok = false;
    }
    if (!ok) { puts("No"); return 0; }
    printf("Yes\n%d\n", (int)groups.size());
    for (auto& gr : groups) {
        printf("%d", (int)gr.size());
        for (int x : gr) printf(" %d", x + 1);
        putchar('\n');
    }
    return 0;
}
