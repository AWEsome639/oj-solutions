#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

int n;
ll w[30005];
vector<int> st;

/* exact hash table storing states (sorted sets) in a flat arena */
static inline uint64_t mix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
struct Slot {
    uint64_t h;
    int off, len;
    ll val;
};
vector<Slot> tab;
int tabCap, tabMask, tabUsed;
vector<int> arena;

static inline uint64_t stateHash(const vector<int>& v) {
    uint64_t h = 0x123456789abcdefULL;
    for (size_t i = 0; i < v.size(); i++) {
        h ^= mix64((uint64_t)v[i] + 0x9e3779b9ULL);
        h = (h << 27) | (h >> 37);
        h = h * 0x94d049bb133111ebULL + 1;
    }
    h ^= (uint64_t)v.size() * 0xbf58476d1ce4e5b9ULL;
    return mix64(h);
}
void initTable(int cap) {
    tabCap = cap; tabMask = cap - 1; tabUsed = 0;
    tab.assign(cap, Slot{0, 0, 0, 0});
}
void rehash() {
    vector<Slot> old = tab;
    int oldCap = tabCap;
    initTable(oldCap * 2);
    for (int i = 0; i < oldCap; i++) if (old[i].len) {
        int p = (int)(old[i].h & tabMask);
        while (tab[p].len) p = (p + 1) & tabMask;
        tab[p] = old[i];
        tabUsed++;
    }
}
// returns pointer to slot if found, else NULL
Slot* findSlot(const vector<int>& v, uint64_t h) {
    int p = (int)(h & tabMask);
    while (tab[p].len) {
        if (tab[p].h == h && tab[p].len == (int)v.size()) {
            const int* a = &arena[tab[p].off];
            bool eq = true;
            for (int i = 0; i < tab[p].len; i++) if (a[i] != v[i]) { eq = false; break; }
            if (eq) return &tab[p];
        }
        p = (p + 1) & tabMask;
    }
    return NULL;
}
void insertState(const vector<int>& v, uint64_t h, ll val) {
    if ((tabUsed + 1) * 10 > tabCap * 7) rehash();
    int p = (int)(h & tabMask);
    while (tab[p].len) p = (p + 1) & tabMask;
    int off = (int)arena.size();
    for (size_t i = 0; i < v.size(); i++) arena.push_back(v[i]);
    tab[p].h = h; tab[p].off = off; tab[p].len = (int)v.size(); tab[p].val = val;
    tabUsed++;
}

static inline int pushv(int x) {
    int i = (int)st.size();
    while (i > 0 && st[i - 1] > x) --i;
    if (i > 0 && st[i - 1] == x) return -1;
    st.insert(st.begin() + i, x);
    return i;
}
static inline void popv(int i) {
    if (i != -1) st.erase(st.begin() + i);
}
ll dfs() {
    uint64_t h = stateHash(st);
    Slot* sl = findSlot(st, h);
    if (sl) return sl->val;
    ll ans;
    if (st.size() == 1) {
        ans = w[1];
    } else {
        ans = INF;
        int x = st.back(), f;
        st.pop_back();
        f = pushv(x - 1);
        ans = min(ans, dfs());
        popv(f);
        for (int d = 2; (ll)d * d <= x; d++) {
            if (x % d == 0) {
                int f1 = pushv(d);
                int f2 = pushv(x / d);
                ans = min(ans, dfs());
                popv(f2);
                popv(f1);
            }
        }
        st.push_back(x);
        ans += w[x];
    }
    insertState(st, h, ans);
    return ans;
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%lld", &w[i]);
    initTable(1 << 20);
    arena.reserve(3000000);
    st.push_back(1);
    string out;
    out.reserve((size_t)n * 12);
    char buf[24];
    for (int i = 1; i <= n; i++) {
        int f = pushv(i);
        ll ans = dfs();
        popv(f);
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
