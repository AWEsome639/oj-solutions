// UOJ #839 龙门题字   standard IO, main reads stdin only
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
static const int MAXN = 200005;
int n, m;
int a[MAXN];
int ol[MAXN], orr[MAXN], off_[MAXN];   // op l, r, offset in xtab
int xtab[2000006];
// CSR: ops covering each position
int chead[MAXN], cnxt[2000006], cval[2000006]; int ctot = 0;
static inline void addCover(int j, int op) { cnxt[ctot] = chead[j]; cval[ctot] = op; chead[j] = ctot; ++ctot; }
// block-state: vector of (be,op) sorted by be
struct State { vector<int> be, op, ban; };
static bool eqState(const State &A, const State &B) {
    if (A.be.size() != B.be.size()) return false;
    for (size_t i = 0; i < A.be.size(); ++i) if (A.be[i] != B.be[i] || A.op[i] != B.op[i]) return false;
    return true;
}
int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i) chead[i] = -1;
    int xp = 0;
    for (int i = 0; i < m; ++i) {
        int l, r; scanf("%d %d", &l, &r);
        ol[i] = l; orr[i] = r; off_[i] = xp;
        for (int k = 0; k < r - l + 1; ++k) scanf("%d", &xtab[xp + k]);
        xp += r - l + 1;
        for (int j = l; j <= r; ++j) addCover(j, i);
    }
    vector<State> st; st.push_back(State());
    vector<int> ans(n + 1, 0);
    vector<State> nxt;
    for (int j = 1; j <= n; ++j) {
        int best = -1; nxt.clear();
        for (size_t si = 0; si < st.size(); ++si) {
            State &s = st[si];
            // prune blockers whose r < j
            int k = 0;
            for (size_t t = 0; t < s.be.size(); ++t) if (orr[s.op[t]] >= j) { s.be[k] = s.be[t]; s.op[k] = s.op[t]; ++k; }
            s.be.resize(k); s.op.resize(k);
            // original value allowed only when no blocker reaches j
            if (k == 0) {
                State ns = s;
                // ban every op covering j, merge into ns.ban
                for (int e = chead[j]; e != -1; e = cnxt[e]) ns.ban.push_back(cval[e]);
                sort(ns.ban.begin(), ns.ban.end());
                ns.ban.erase(unique(ns.ban.begin(), ns.ban.end()), ns.ban.end());
                if (a[j] > best) { best = a[j]; nxt.clear(); nxt.push_back(ns); }
                else if (a[j] == best) nxt.push_back(ns);
            }
            for (int e = chead[j]; e != -1; e = cnxt[e]) {
                int q = cval[e];
                if (!s.ban.empty() && binary_search(s.ban.begin(), s.ban.end(), q)) continue;
                // max be among blockers with op != q  (blockers sorted by be ascending)
                int mx = 0;
                for (int t = k - 1; t >= 0; --t) if (s.op[t] != q) { mx = s.be[t]; break; }
                if (ol[q] <= mx) continue;
                int v = xtab[off_[q] + (j - ol[q])];
                State ns = s;
                if (k > 0 && ns.op[k-1] == q) ns.be[k-1] = j;
                else { ns.be.push_back(j); ns.op.push_back(q); }
                if (v > best) { best = v; nxt.clear(); nxt.push_back(ns); }
                else if (v == best) {
                    bool dup = false;
                    if (nxt.size() < 400) for (size_t t = 0; t < nxt.size(); ++t)
                        if (eqState(nxt[t], ns) && nxt[t].ban == ns.ban) { dup = true; break; }
                    if (!dup && nxt.size() < 400) nxt.push_back(ns);
                }
            }
        }
        ans[j] = best;
        st.swap(nxt);
        if (st.empty()) { // unreachable in theory
            for (int t = j + 1; t <= n; ++t) ans[t] = a[t];
            break;
        }
    }
    for (int i = 1; i <= n; ++i) printf("%d%c", ans[i], i == n ? '\n' : ' ');
    return 0;
}
