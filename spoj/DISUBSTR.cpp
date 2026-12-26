#include <bits/stdc++.h>
using namespace std;

struct State {
    int len, link;
    map<unsigned char, int> next;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    string line;
    getline(cin, line);
    for (int tc = 0; tc < T; tc++) {
        if (!getline(cin, line)) break;
        while (line.empty() && cin) {
            if (!getline(cin, line)) break;
        }
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
        int n = (int)line.size();
        vector<State> st(2 * n + 5);
        int sz = 1, last = 0;
        st[0].len = 0;
        st[0].link = -1;
        for (int i = 0; i < n; i++) {
            unsigned char c = (unsigned char)line[i];
            int cur = sz++;
            st[cur].len = st[last].len + 1;
            st[cur].link = -1;
            st[cur].next.clear();
            int p = last;
            while (p != -1 && !st[p].next.count(c)) {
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
                    while (p != -1 && st[p].next.count(c) && st[p].next[c] == q) {
                        st[p].next[c] = clone;
                        p = st[p].link;
                    }
                    st[q].link = clone;
                    st[cur].link = clone;
                }
            }
            last = cur;
        }
        long long ans = 0;
        for (int v = 1; v < sz; v++) {
            ans += (long long)(st[v].len - st[st[v].link].len);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
