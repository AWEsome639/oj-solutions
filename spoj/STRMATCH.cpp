#include <bits/stdc++.h>
using namespace std;
struct State {
    int next[26];
    int link, len, occ;
    State() { memset(next, -1, sizeof(next)); link = -1; len = 0; occ = 0; }
};
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    static char buf[500005];
    scanf("%s", buf);
    string S = buf;
    int n = (int)S.size();
    vector<State> st(2 * n + 5);
    int sz = 1, last = 0;
    for (int i = 0; i < n; ++i) {
        int c = S[i] - 'a';
        int cur = sz++;
        st[cur] = State();
        st[cur].len = st[last].len + 1;
        st[cur].occ = 1;
        int p = last;
        while (p != -1 && st[p].next[c] == -1) { st[p].next[c] = cur; p = st[p].link; }
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {
                int clone = sz++;
                st[clone] = st[q];
                st[clone].len = st[p].len + 1;
                st[clone].occ = 0;
                while (p != -1 && st[p].next[c] == q) { st[p].next[c] = clone; p = st[p].link; }
                st[q].link = clone;
                st[cur].link = clone;
            }
        }
        last = cur;
    }
    vector<int> cnt(n + 1, 0), order(sz);
    for (int i = 0; i < sz; ++i) cnt[st[i].len]++;
    for (int i = 1; i <= n; ++i) cnt[i] += cnt[i - 1];
    for (int i = sz - 1; i >= 0; --i) order[--cnt[st[i].len]] = i;
    for (int i = sz - 1; i >= 1; --i) {
        int v = order[i];
        if (st[v].link >= 0) st[st[v].link].occ += st[v].occ;
    }
    string out;
    for (int qi = 0; qi < Q; ++qi) {
        scanf("%s", buf);
        int v = 0;
        bool ok = true;
        for (int j = 0; buf[j]; ++j) {
            int c = buf[j] - 'a';
            if (c < 0 || c >= 26 || st[v].next[c] == -1) { ok = false; break; }
            v = st[v].next[c];
        }
        out += to_string(ok ? st[v].occ : 0);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
