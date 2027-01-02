// PLNDTREE - Palindrome in a Tree
// Euler tour maps each subtree to an interval; BIT keeps per-node parity mask
// (26 bits). A subtree can be rearranged into a palindrome iff the XOR of its
// interval mask has at most one odd-count character.
#include <cstdio>
#include <vector>
#include <stack>
#include <string>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void upd(int i, int v) {
        for (; i <= n; i += i & -i) t[i] ^= v;
    }
    int pref(int i) {
        int r = 0;
        for (; i > 0; i -= i & -i) r ^= t[i];
        return r;
    }
    int range(int l, int r) { return pref(r) ^ pref(l - 1); }
};

static int popcount26(int x) {
    int c = 0;
    while (x) { c += x & 1; x >>= 1; }
    return c;
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    string s;
    char buf[100005];
    scanf("%s", buf);
    s = buf;

    vector<int> tin(N + 1), tout(N + 1), pos(N + 1);
    int timer = 0;
    stack<tuple<int, int, int>> st;
    st.push(make_tuple(1, 0, 0));
    while (!st.empty()) {
        auto top = st.top(); st.pop();
        int u = get<0>(top), p = get<1>(top), state = get<2>(top);
        if (state == 0) {
            tin[u] = ++timer;
            pos[u] = timer;
            st.push(make_tuple(u, p, 1));
            for (int v : adj[u]) {
                if (v != p) st.push(make_tuple(v, u, 0));
            }
        } else {
            tout[u] = timer;
        }
    }

    BIT bit(N);
    vector<int> mask(N + 1);
    for (int u = 1; u <= N; ++u) {
        mask[u] = 1 << (s[u - 1] - 'a');
        bit.upd(pos[u], mask[u]);
    }

    int M;
    scanf("%d", &M);
    while (M--) {
        int type;
        scanf("%d", &type);
        if (type == 0) {
            int x; char c[2];
            scanf("%d %s", &x, c);
            int nm = 1 << (c[0] - 'a');
            bit.upd(pos[x], mask[x] ^ nm);
            mask[x] = nm;
        } else {
            int x;
            scanf("%d", &x);
            int m = bit.range(tin[x], tout[x]);
            printf("%s\n", popcount26(m) <= 1 ? "YES" : "NO");
        }
    }
    return 0;
}
