#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int ALPHA = 26;

struct State {
    int len, link;
    int next[ALPHA];
};

State st[MAXN];
int sz, last;

void sam_init() {
    sz = 1;
    last = 0;
    st[0].len = 0;
    st[0].link = -1;
    memset(st[0].next, -1, sizeof(st[0].next));
}

void sam_extend(int c) {
    int cur = sz++;
    st[cur].len = st[last].len + 1;
    memset(st[cur].next, -1, sizeof(st[cur].next));
    int p = last;
    while (p != -1 && st[p].next[c] == -1) {
        st[p].next[c] = cur;
        p = st[p].link;
    }
    if (p == -1) {
        st[cur].link = 0;
    } else {
        int q = st[p].next[c];
        if (st[p].len + 1 == st[q].len) {
            st[cur].link = q;
        } else {
            int clone = sz++;
            st[clone].len = st[p].len + 1;
            memcpy(st[clone].next, st[q].next, sizeof(st[q].next));
            st[clone].link = st[q].link;
            while (p != -1 && st[p].next[c] == q) {
                st[p].next[c] = clone;
                p = st[p].link;
            }
            st[q].link = st[cur].link = clone;
        }
    }
    last = cur;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    vector<string> strs;
    string s;
    while (cin >> s) {
        strs.push_back(s);
    }
    if (strs.empty()) {
        cout << 0 << "\n";
        return 0;
    }

    sam_init();
    for (char ch : strs[0]) {
        sam_extend(ch - 'a');
    }

    vector<int> order(sz);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) {
        return st[a].len > st[b].len;
    });

    vector<int> common(sz);
    for (int i = 0; i < sz; ++i) common[i] = st[i].len;

    for (int idx = 1; idx < (int)strs.size(); ++idx) {
        const string &t = strs[idx];
        vector<int> best(sz, 0);
        int v = 0, l = 0;
        for (char ch : t) {
            int c = ch - 'a';
            while (v != -1 && st[v].next[c] == -1) {
                v = st[v].link;
                if (v != -1) l = min(l, st[v].len);
            }
            if (v == -1) {
                v = 0;
                l = 0;
            } else {
                v = st[v].next[c];
                ++l;
                best[v] = max(best[v], l);
            }
        }

        for (int i = 0; i < sz; ++i) {
            int u = order[i];
            if (st[u].link != -1) {
                int p = st[u].link;
                best[p] = max(best[p], min(best[u], st[p].len));
            }
        }

        for (int i = 0; i < sz; ++i) {
            common[i] = min(common[i], best[i]);
        }
    }

    int ans = 0;
    for (int i = 0; i < sz; ++i) ans = max(ans, common[i]);
    cout << ans << "\n";
    return 0;
}
