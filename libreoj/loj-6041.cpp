#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    string s;
    cin >> s;
    s = " " + s;

    int maxStates = 2 * n + 5;
    vector<array<int, 2> > ch(maxStates);
    vector<int> link(maxStates, 0), len(maxStates, 0), posState(n + 1);
    int last = 1, sz = 2; // states 1..sz-1 used
    ch[1][0] = ch[1][1] = 0; link[1] = 0; len[1] = 0;
    for (int i = 1; i <= n; i++) {
        int c = s[i] - '0';
        int cur = sz++;
        ch[cur][0] = ch[cur][1] = 0;
        len[cur] = len[last] + 1;
        link[cur] = 0;
        int p = last;
        while (p && ch[p][c] == 0) { ch[p][c] = cur; p = link[p]; }
        if (!p) link[cur] = 1;
        else {
            int q = ch[p][c];
            if (len[p] + 1 == len[q]) link[cur] = q;
            else {
                int clone = sz++;
                ch[clone][0] = ch[q][0]; ch[clone][1] = ch[q][1];
                len[clone] = len[p] + 1;
                link[clone] = link[q];
                while (p && ch[p][c] == q) { ch[p][c] = clone; p = link[p]; }
                link[q] = clone;
                link[cur] = clone;
            }
        }
        last = cur;
        posState[i] = cur;
    }

    vector< set<int> > S(sz + 2);
    for (int i = 1; i <= n; i++) S[posState[i]].insert(i);

    vector<int> stateOrder;
    stateOrder.reserve(sz);
    for (int v = 1; v < sz; v++) stateOrder.push_back(v);
    sort(stateOrder.begin(), stateOrder.end(), [&](int a, int b) { return len[a] > len[b]; });

    vector< vector<pair<int, int> > > events(n + 1);
    for (size_t oi = 0; oi < stateOrder.size(); oi++) {
        int x = stateOrder[oi];
        if (x == 1) continue;
        int p = link[x];
        if (S[p].size() < S[x].size()) S[p].swap(S[x]);
        int val = len[p];
        for (set<int>::iterator it = S[x].begin(); it != S[x].end(); ++it) {
            int pos = *it;
            pair<set<int>::iterator, bool> ins = S[p].insert(pos);
            set<int>::iterator jt = ins.first;
            if (jt != S[p].begin()) {
                set<int>::iterator pit = jt; --pit;
                events[pos].push_back(make_pair(*pit, val));
            }
            set<int>::iterator nit = jt; ++nit;
            if (nit != S[p].end()) {
                events[*nit].push_back(make_pair(pos, val));
            }
        }
        S[x].clear();
    }

    vector< vector<pair<int, int> > > queries(n + 1);
    for (int qi = 0; qi < m; qi++) {
        int l, r; cin >> l >> r;
        queries[r].push_back(make_pair(l, qi));
    }
    vector<int> ans(m, 0);
    int base = 1;
    while (base < n) base <<= 1;
    vector<int> seg(2 * base, 0);
    for (int i = 1; i <= n; i++) {
        for (size_t k = 0; k < events[i].size(); k++) {
            int pos = events[i][k].first;
            int v = events[i][k].second;
            int idx = base + pos - 1;
            if (v > seg[idx]) {
                seg[idx] = v;
                idx >>= 1;
                while (idx) {
                    int nv = seg[idx << 1] > seg[idx << 1 | 1] ? seg[idx << 1] : seg[idx << 1 | 1];
                    if (seg[idx] == nv) break;
                    seg[idx] = nv;
                    idx >>= 1;
                }
            }
        }
        for (size_t k = 0; k < queries[i].size(); k++) {
            int l = queries[i][k].first, id = queries[i][k].second;
            int L = base + l - 1, R = base + i - 1;
            int res = 0;
            while (L <= R) {
                if (L & 1) res = max(res, seg[L++]);
                if (!(R & 1)) res = max(res, seg[R--]);
                L >>= 1; R >>= 1;
            }
            ans[id] = res;
        }
    }
    string out;
    out.reserve((size_t)m * 8);
    char buf[16];
    for (int i = 0; i < m; i++) {
        int len_ = snprintf(buf, sizeof(buf), "%d\n", ans[i]);
        out.append(buf, len_);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
