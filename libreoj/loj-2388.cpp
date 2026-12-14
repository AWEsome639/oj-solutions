#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;

struct State {
    int len, link;
    int next[ALPHA];
    int owner; // -1 none, -2 mixed, >=0 single string id
};

vector<State> st;
int last;

void init() {
    st.clear();
    State s;
    s.len = 0; s.link = -1; s.owner = -1;
    fill(s.next, s.next + ALPHA, -1);
    st.push_back(s);
    last = 0;
}

void extend(int c, int id) {
    int cur = st.size();
    State ns;
    ns.len = st[last].len + 1;
    ns.link = -1;
    ns.owner = id;
    fill(ns.next, ns.next + ALPHA, -1);
    st.push_back(ns);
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
            int clone = st.size();
            State cs = st[q];
            cs.len = st[p].len + 1;
            cs.owner = -1;
            st.push_back(cs);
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

int main() {
    int n;
    scanf("%d", &n);
    init();
    vector<long long> ans(n, 0);
    char buf[1000005];
    for (int id = 0; id < n; id++) {
        scanf("%s", buf);
        last = 0;
        for (char* p = buf; *p; p++)
            extend((*p) - 'a', id);
    }
    int sz = st.size();
    vector<int> order(sz);
    vector<int> cnt(sz + 1, 0);
    for (int i = 0; i < sz; i++) cnt[st[i].len]++;
    for (int i = 1; i <= sz; i++) cnt[i] += cnt[i - 1];
    for (int i = sz - 1; i >= 0; i--) order[--cnt[st[i].len]] = i;
    for (int i = sz - 1; i >= 0; i--) {
        int v = order[i];
        if (st[v].link <= 0) continue;
        int u = st[v].link;
        if (st[v].owner == -2) st[u].owner = -2;
        else if (st[u].owner == -1) st[u].owner = st[v].owner;
        else if (st[u].owner != st[v].owner) st[u].owner = -2;
    }
    for (int v = 1; v < sz; v++) {
        if (st[v].owner >= 0)
            ans[st[v].owner] += st[v].len - st[st[v].link].len;
    }
    for (int i = 0; i < n; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O(total length), Memory: O(total length * 26)
