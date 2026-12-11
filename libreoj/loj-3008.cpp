#include <cstdio>
#include <vector>
using namespace std;

typedef unsigned long long ull;

static int n;
static vector<int> lc, rc, val, sz;
static vector<ull> hf1, hb1, hf2, hb2;

static int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    int s = 1;
    if (c == '-') { s = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * s;
}

int main() {
    freopen("tree.in", "r", stdin);
    freopen("tree.out", "w", stdout);
    n = readInt();
    val.assign(n + 1, 0);
    lc.assign(n + 1, 0);
    rc.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) val[i] = readInt();
    for (int i = 1; i <= n; ++i) {
        lc[i] = readInt();
        rc[i] = readInt();
        if (lc[i] < 0) lc[i] = 0;
        if (rc[i] < 0) rc[i] = 0;
    }
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        if (lc[u]) st.push_back(lc[u]);
        if (rc[u]) st.push_back(rc[u]);
    }
    sz.assign(n + 1, 0);
    hf1.assign(n + 1, 0); hb1.assign(n + 1, 0);
    hf2.assign(n + 1, 0); hb2.assign(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        int l = lc[u], r = rc[u];
        sz[u] = 1 + sz[l] + sz[r];
        hf1[u] = (ull)val[u] * 1000003ULL + hf1[l] * 1000033ULL + hf1[r] * 1000037ULL + (ull)sz[u] * 1000039ULL;
        hb1[u] = (ull)val[u] * 1000003ULL + hb1[r] * 1000033ULL + hb1[l] * 1000037ULL + (ull)sz[u] * 1000039ULL;
        hf2[u] = (ull)val[u] * 1000081ULL + hf2[l] * 1000099ULL + hf2[r] * 1000117ULL + (ull)sz[u] * 1000121ULL;
        hb2[u] = (ull)val[u] * 1000081ULL + hb2[r] * 1000099ULL + hb2[l] * 1000117ULL + (ull)sz[u] * 1000121ULL;
    }
    int ans = 0;
    for (int u = 1; u <= n; ++u) {
        int l = lc[u], r = rc[u];
        if (sz[l] != sz[r]) continue;
        if (hf1[l] == hb1[r] && hf1[r] == hb1[l] && hf2[l] == hb2[r] && hf2[r] == hb2[l]) {
            if (sz[u] > ans) ans = sz[u];
        }
    }
    printf("%d\n", ans);
    return 0;
}
