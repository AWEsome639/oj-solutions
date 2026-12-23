#include <bits/stdc++.h>
using namespace std;

struct State {
    int next[26];
    int link;
    int len;
    int cnt;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int L;
    if (!(cin >> L)) return 0;

    string s;
    cin >> s;
    int n = (int)s.size();

    vector<State> st(2 * n + 5);

    memset(st[0].next, -1, sizeof(st[0].next));
    st[0].link = -1;
    st[0].len = 0;
    st[0].cnt = 0;

    int sz = 1;
    int last = 0;

    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';

        int cur = sz++;
        memset(st[cur].next, -1, sizeof(st[cur].next));
        st[cur].len = st[last].len + 1;
        st[cur].link = 0;
        st[cur].cnt = 1;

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
                st[clone] = st[q];
                st[clone].len = st[p].len + 1;
                st[clone].cnt = 0;

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }

                st[q].link = st[cur].link = clone;
            }
        }

        last = cur;
    }

    vector<int> bucket(n + 1, 0);
    for (int i = 0; i < sz; i++) {
        bucket[st[i].len]++;
    }
    for (int i = 1; i <= n; i++) {
        bucket[i] += bucket[i - 1];
    }

    vector<int> order(sz);
    for (int i = sz - 1; i >= 0; i--) {
        order[--bucket[st[i].len]] = i;
    }

    for (int i = sz - 1; i > 0; i--) {
        int v = order[i];
        if (st[v].link >= 0) {
            st[st[v].link].cnt += st[v].cnt;
        }
    }

    int ans = 0;
    for (int i = 1; i < sz; i++) {
        if (st[i].cnt >= 2 && st[i].len > ans) {
            ans = st[i].len;
        }
    }

    cout << ans << '\n';
    return 0;
}
