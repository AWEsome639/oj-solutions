#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXK = 50;
static const unsigned long long BASE = 137ULL;

int n, m;
vector<int> a, prv, nxt;

struct Entry { unsigned long long key; int val; int next; };
vector<Entry> ent;
vector<int> head;

static inline unsigned long long encode(unsigned long long h, int len) {
    return h * 53ULL + (unsigned)len;
}

static void add_entry(unsigned long long h, int len, int delta) {
    unsigned long long key = encode(h, len);
    int idx = (int)(key % head.size());
    for (int i = head[idx]; i; i = ent[i].next) {
        if (ent[i].key == key) {
            ent[i].val = (ent[i].val + delta) % MOD;
            if (ent[i].val < 0) ent[i].val += MOD;
            return;
        }
    }
    int v = delta % MOD;
    if (v < 0) v += MOD;
    ent.push_back({key, v, head[idx]});
    head[idx] = (int)ent.size() - 1;
}

static int get_entry(unsigned long long h, int len) {
    unsigned long long key = encode(h, len);
    int idx = (int)(key % head.size());
    for (int i = head[idx]; i; i = ent[i].next) {
        if (ent[i].key == key) return ent[i].val;
    }
    return 0;
}

static void enumerate_link(int x, int y, int delta) {
    vector<int> L;
    for (int t = x; t && (int)L.size() < MAXK; t = prv[t]) L.push_back(a[t]);
    vector<int> R;
    for (int t = y; t && (int)R.size() < MAXK; t = nxt[t]) R.push_back(a[t]);
    for (int li = 0; li < (int)L.size(); ++li) {
        unsigned long long h = 0;
        int len = 0;
        for (int q = li; q >= 0; --q) { h = h * BASE + (unsigned)L[q]; ++len; }
        for (int rj = 0; rj < (int)R.size() && len < MAXK; ++rj) {
            h = h * BASE + (unsigned)R[rj];
            ++len;
            add_entry(h, len, delta);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    a.assign(n + 1, 0);
    prv.assign(n + 1, 0);
    nxt.assign(n + 1, 0);
    head.assign(1 << 20, 0);
    ent.reserve(1 << 20);
    ent.push_back({0ULL, 0, 0}); // dummy null node
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        add_entry((unsigned)a[i], 1, 1);
    }
    vector<unsigned long long> pw(MAXK + 1);
    pw[0] = 1;
    for (int i = 1; i <= MAXK; ++i) pw[i] = pw[i - 1] * BASE;

    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {
            int x, y;
            cin >> x >> y;
            enumerate_link(x, y, +1);
            nxt[x] = y;
            prv[y] = x;
        } else if (op == 2) {
            int x;
            cin >> x;
            int y = nxt[x];
            enumerate_link(x, y, -1);
            nxt[x] = 0;
            prv[y] = 0;
        } else {
            string s;
            int k;
            cin >> s >> k;
            int L = (int)s.size();
            unsigned long long h = 0;
            for (int i = 0; i < k; ++i) h = h * BASE + (unsigned)(s[i] - '0');
            long long ans = get_entry(h, k);
            for (int i = k; i < L; ++i) {
                h = h * BASE + (unsigned)(s[i] - '0') - pw[k] * (unsigned)(s[i - k] - '0');
                ans = ans * get_entry(h, k) % MOD;
            }
            cout << ans << '\n';
        }
    }
    return 0;
}
