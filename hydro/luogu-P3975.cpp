#include <bits/stdc++.h>
using namespace std;

struct State {
    int next[26];
    int link;
    int len;
    int occ;
    long long dp;

    State() : link(-1), len(0), occ(0), dp(0) {
        fill(next, next + 26, -1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    int t;
    long long k;
    cin >> t >> k;

    int n = (int)s.size();

    vector<State> st;
    st.reserve(2 * n + 5);
    st.emplace_back();

    int last = 0;

    for (int i = 0; i < n; ++i) {
        int c = s[i] - 'a';

        int cur = (int)st.size();
        st.emplace_back();

        st[cur].len = st[last].len + 1;
        st[cur].occ = 1;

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
                int clone = (int)st.size();
                st.emplace_back();

                st[clone].len = st[p].len + 1;
                st[clone].link = st[q].link;
                st[clone].occ = 0;

                copy(st[q].next, st[q].next + 26, st[clone].next);

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }

                st[q].link = clone;
                st[cur].link = clone;
            }
        }

        last = cur;
    }

    int sz = (int)st.size();

    vector<int> cnt(n + 1, 0);
    for (int i = 0; i < sz; ++i) {
        ++cnt[st[i].len];
    }

    for (int i = 1; i <= n; ++i) {
        cnt[i] += cnt[i - 1];
    }

    vector<int> order(sz);
    for (int i = sz - 1; i >= 0; --i) {
        order[--cnt[st[i].len]] = i;
    }

    for (int i = sz - 1; i > 0; --i) {
        int v = order[i];
        int p = st[v].link;

        if (p != -1) {
            st[p].occ += st[v].occ;
        }
    }

    const long long LIM = 1000000000000000000LL;

    for (int i = sz - 1; i >= 0; --i) {
        int v = order[i];
        long long total = 0;

        for (int c = 0; c < 26; ++c) {
            int u = st[v].next[c];
            if (u == -1) continue;

            long long w = (t == 1 ? (long long)st[u].occ : 1LL);
            long long add = st[u].dp + w;

            if (add > LIM) add = LIM;

            if (total >= LIM - add) {
                total = LIM;
                break;
            }

            total += add;
        }

        st[v].dp = total;
    }

    if (st[0].dp < k) {
        cout << -1 << '\n';
        return 0;
    }

    string ans;
    ans.reserve(n);

    int v = 0;

    while (true) {
        for (int c = 0; c < 26; ++c) {
            int u = st[v].next[c];
            if (u == -1) continue;

            long long w = (t == 1 ? (long long)st[u].occ : 1LL);
            long long cntHere = st[u].dp + w;

            if (cntHere > LIM) cntHere = LIM;

            if (k > cntHere) {
                k -= cntHere;
                continue;
            }

            ans.push_back((char)('a' + c));

            if (k <= w) {
                cout << ans << '\n';
                return 0;
            }

            k -= w;
            v = u;
            break;
        }
    }

    return 0;
}
