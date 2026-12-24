#include <bits/stdc++.h>
using namespace std;
// ROI 2017 Day 2 Accumulator (storage)
// t's run boundaries must be a subset of s's run boundaries; split s's runs by t's runs.
// Runs at a t-boundary are frozen (must already have target char).
// Inside each part only flip a non-target run strictly shorter than an existing neighbour;
// flipping merges it with its neighbour(s) into target-color run(s).
static bool solve_group(const vector<char>& col, const vector<int>& ln, int a, int b, char target) {
    int m = b - a + 1;
    if (m == 1) return col[a] == target;
    vector<int> L(m), R(m), l(m);
    vector<char> alive(m, 1);
    for (int i = 0; i < m; ++i) { L[i] = i - 1; R[i] = (i + 1 < m ? i + 1 : -1); l[i] = ln[a + i]; }
    vector<int> st; st.reserve(m);
    auto eligible = [&](int i) -> bool {
        if (i < 0 || i >= m || !alive[i] || col[a + i] == target) return false;
        int lf = L[i], rt = R[i];
        return (lf != -1 && l[lf] > l[i]) || (rt != -1 && l[rt] > l[i]);
    };
    for (int i = 0; i < m; ++i) if (eligible(i)) st.push_back(i);
    int cnt = m;
    while (!st.empty()) {
        int i = st.back(); st.pop_back();
        if (!eligible(i)) continue;
        int lf = L[i], rt = R[i];
        if (lf == -1 && rt == -1) continue;
        if (lf == -1) {
            l[rt] += l[i]; L[rt] = -1; alive[i] = 0; --cnt;
            int nr = R[rt];
            if (nr != -1 && eligible(nr)) st.push_back(nr);
        } else if (rt == -1) {
            l[lf] += l[i]; R[lf] = -1; alive[i] = 0; --cnt;
            int nl = L[lf];
            if (nl != -1 && eligible(nl)) st.push_back(nl);
        } else {
            l[lf] += l[i] + l[rt];
            R[lf] = R[rt];
            alive[i] = 0; alive[rt] = 0; cnt -= 2;
            if (R[lf] != -1) L[R[lf]] = lf;
            int nr = R[lf], nl = L[lf];
            if (nr != -1 && eligible(nr)) st.push_back(nr);
            if (nl != -1 && eligible(nl)) st.push_back(nl);
        }
    }
    if (cnt != 1) return false;
    int rep = -1;
    for (int i = 0; i < m; ++i) if (alive[i]) { rep = i; break; }
    return rep != -1 && col[a + rep] == target;
}
int main() {
    int q;
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        static char buf[2000005];
        char *s = buf; scanf("%s", s);
        char *t = buf + 1000002; scanf("%s", t);
        vector<char> sc, tc; vector<int> sl, tl;
        for (char *p = s; *p; ++p) {
            if (!sc.empty() && sc.back() == *p) sl.back()++;
            else { sc.push_back(*p); sl.push_back(1); }
        }
        for (char *p = t; *p; ++p) {
            if (!tc.empty() && tc.back() == *p) tl.back()++;
            else { tc.push_back(*p); tl.push_back(1); }
        }
        int ns = (int)sc.size(), nt = (int)tc.size();
        int si = 0; bool ok = true;
        for (int j = 0; j < nt && ok; ++j) {
            int need = tl[j], have = 0, a = si, b;
            while (si < ns && have < need) { have += sl[si]; ++si; }
            if (have != need) { ok = false; break; }
            b = si - 1;
            if (j > 0 && sc[a] != tc[j]) { ok = false; break; }
            if (j < nt - 1 && sc[b] != tc[j]) { ok = false; break; }
            if (!solve_group(sc, sl, a, b, tc[j])) { ok = false; break; }
        }
        if (si != ns) ok = false;
        puts(ok ? "Yes" : "No");
    }
    return 0;
}
