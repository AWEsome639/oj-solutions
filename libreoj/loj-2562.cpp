#include <bits/stdc++.h>
using namespace std;

/* Destroy.
   Build the block-cut (round-square) tree of the graph.  A city c wins a round
   iff c is not occupied and removing c splits the occupied cities into at least
   two different parts.  Only nodes on a path between two occupied cities can
   qualify, so each query builds the virtual tree of the occupied set (plus the
   pairwise LCAs): virtual nodes are tested directly and the interior of every
   compressed edge is counted with a prefix sum of round nodes. */

static const int MAXV = 400005;

int n, m;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string output;
    while (T--) {
        scanf("%d %d", &n, &m);
        vector<int> eu(m), ev(m);
        vector<int> ghead(n + 1, -1), gnxt, gto;
        gnxt.reserve(2 * m); gto.reserve(2 * m);
        for (int i = 0; i < m; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            eu[i] = u; ev[i] = v;
            gnxt.push_back(ghead[u]); gto.push_back(v); ghead[u] = (int)gnxt.size() - 1;
            gnxt.push_back(ghead[v]); gto.push_back(u); ghead[v] = (int)gnxt.size() - 1;
        }
        /* ---------- biconnected components ---------- */
        vector<int> dfn(n + 1, 0), low(n + 1, 0), it(n + 1, -1), parEdge(n + 1, -1);
        vector<int> estack;
        vector<int> frame;
        vector<vector<int> > blocks;
        int timer = 0;
        for (int r = 1; r <= n; ++r) {
            if (dfn[r]) continue;
            dfn[r] = low[r] = ++timer;
            it[r] = ghead[r];
            parEdge[r] = -1;
            frame.push_back(r);
            while (!frame.empty()) {
                int u = frame.back();
                if (it[u] != -1) {
                    int e = it[u];
                    it[u] = gnxt[e];
                    int v = gto[e];
                    if (parEdge[u] != -1 && e == (parEdge[u] ^ 1)) continue;
                    if (!dfn[v]) {
                        estack.push_back(e >> 1);
                        dfn[v] = low[v] = ++timer;
                        it[v] = ghead[v];
                        parEdge[v] = e;
                        frame.push_back(v);
                    } else if (dfn[v] < dfn[u]) {
                        estack.push_back(e >> 1);
                        if (dfn[v] < low[u]) low[u] = dfn[v];
                    }
                } else {
                    frame.pop_back();
                    if (!frame.empty()) {
                        int p = frame.back();
                        if (low[u] < low[p]) low[p] = low[u];
                        if (low[u] >= dfn[p]) {
                            vector<int> vs;
                            while (true) {
                                int e = estack.back();
                                estack.pop_back();
                                vs.push_back(eu[e]);
                                vs.push_back(ev[e]);
                                if (e == (parEdge[u] >> 1)) break;
                            }
                            sort(vs.begin(), vs.end());
                            vs.erase(unique(vs.begin(), vs.end()), vs.end());
                            blocks.push_back(vs);
                        }
                    } else {
                        estack.clear();
                    }
                }
            }
        }
        /* ---------- block cut tree ---------- */
        int B = (int)blocks.size();
        int tot = n + B + 2;
        vector<int> bctHead(tot, -1), bctNxt, bctTo;
        bctNxt.reserve(4 * (int)(n + (size_t)m) + 10);
        for (int b = 0; b < B; ++b) {
            int sq = n + 1 + b;
            for (size_t t = 0; t < blocks[b].size(); ++t) {
                int v = blocks[b][t];
                bctNxt.push_back(bctHead[sq]); bctTo.push_back(v); bctHead[sq] = (int)bctNxt.size() - 1;
                bctNxt.push_back(bctHead[v]); bctTo.push_back(sq); bctHead[v] = (int)bctNxt.size() - 1;
            }
        }
        /* ---------- root the tree, depths, tin/tout, round prefixes ---------- */
        int LOGN = 1;
        while ((1 << LOGN) <= tot) ++LOGN;
        vector<vector<int> > up(LOGN, vector<int>(tot, 0));
        vector<int> dep(tot, 0), tin_(tot, 0), tout_(tot, 0), preR(tot, 0), ptr(tot, -1);
        int timerV = 0;
        {
            vector<int> stk;
            stk.push_back(1);
            tin_[1] = ++timerV;
            preR[1] = 1;
            ptr[1] = bctHead[1];
            while (!stk.empty()) {
                int u = stk.back();
                if (ptr[u] != -1) {
                    int e = ptr[u];
                    ptr[u] = bctNxt[e];
                    int v = bctTo[e];
                    if (v == up[0][u]) continue;
                    up[0][v] = u;
                    dep[v] = dep[u] + 1;
                    preR[v] = preR[u] + (v <= n ? 1 : 0);
                    tin_[v] = ++timerV;
                    ptr[v] = bctHead[v];
                    stk.push_back(v);
                } else {
                    tout_[u] = timerV;
                    stk.pop_back();
                }
            }
        }
        for (int j = 1; j < LOGN; ++j)
            for (int v = 1; v < tot; ++v) up[j][v] = up[j - 1][up[j - 1][v]];

        /* ---------- queries ---------- */
        int q;
        scanf("%d", &q);
        vector<int> cnt(tot, 0), parts(tot, 0), vpar(tot, 0), occ(tot, 0);
        vector<int> nodes, sv;
        auto isAnc = [&](int a, int b) { return tin_[a] <= tin_[b] && tout_[b] <= tout_[a]; };
        auto lcaOf = [&](int a, int b) {
            if (isAnc(a, b)) return a;
            if (isAnc(b, a)) return b;
            for (int j = LOGN - 1; j >= 0; --j)
                if (up[j][a] && !isAnc(up[j][a], b)) a = up[j][a];
            return up[0][a];
        };
        while (q--) {
            int k;
            scanf("%d", &k);
            nodes.clear(); sv.clear();
            for (int i = 0; i < k; ++i) {
                int x;
                scanf("%d", &x);
                sv.push_back(x);
                occ[x] = 1;
                nodes.push_back(x);
            }
            sort(nodes.begin(), nodes.end(), [&](int a, int b) { return tin_[a] < tin_[b]; });
            for (int i = 0; i + 1 < k; ++i) nodes.push_back(lcaOf(nodes[i], nodes[i + 1]));
            nodes.push_back(lcaOf(nodes[0], nodes[k - 1]));
            sort(nodes.begin(), nodes.end(), [&](int a, int b) { return tin_[a] < tin_[b]; });
            nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());

            vector<int> stk;
            for (size_t i = 0; i < nodes.size(); ++i) {
                int x = nodes[i];
                cnt[x] = 0;
                parts[x] = 0;
                while (!stk.empty() && !isAnc(stk.back(), x)) stk.pop_back();
                vpar[x] = stk.empty() ? 0 : stk.back();
                stk.push_back(x);
            }
            for (int i = 0; i < k; ++i) cnt[sv[i]] = 1;
            for (int i = (int)nodes.size() - 1; i >= 0; --i) {
                int x = nodes[i];
                int p = vpar[x];
                if (p) {
                    cnt[p] += cnt[x];
                    if (cnt[x] > 0) ++parts[p];
                }
            }
            long long ans = 0;
            for (size_t i = 0; i < nodes.size(); ++i) {
                int x = nodes[i];
                if (x <= n && !occ[x]) {
                    int pc = parts[x] + ((cnt[x] < k) ? 1 : 0);
                    if (pc >= 2) ++ans;
                }
                int p = vpar[x];
                if (p && cnt[x] >= 1 && cnt[x] < k) {
                    int interiorRound = preR[x] - preR[p] - (x <= n ? 1 : 0);
                    ans += interiorRound;
                }
            }
            for (int i = 0; i < k; ++i) occ[sv[i]] = 0;
            char buf[24];
            int len = 0;
            if (ans == 0) buf[len++] = '0';
            else {
                char tmp[24];
                int tl = 0;
                long long v = ans;
                while (v) { tmp[tl++] = char('0' + v % 10); v /= 10; }
                while (tl) buf[len++] = tmp[--tl];
            }
            buf[len++] = '\n';
            output.append(buf, len);
        }
    }
    fputs(output.c_str(), stdout);
    return 0;
}
