#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static ll readLL() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return neg ? -x : x;
}

struct Node {
    ll s;
    int fs, v, w;
};

int main() {
    ll nIn = readLL(), mIn = readLL(), kIn = readLL();
    if (nIn <= 0) return 0;
    int n = (int)nIn, m = (int)mIn;
    ll k = kIn;
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = (int)readLL();
    // count C(n,m), capped at k
    ll total = 1;
    int mm = min(m, n - m);
    for (int i = 1; i <= mm; i++) {
        total = total * (ll)(n - mm + i) / i;
        if (total >= k) break;
    }
    if (total < k) {
        printf("-1\n");
        return 0;
    }
    sort(a.begin(), a.end(), greater<int>());
    vector<ll> w(n);
    for (int i = 0; i < n; i++) w[i] = -(ll)a[i]; // nondecreasing

    ll base = 0;
    for (int i = 0; i < m; i++) base += w[i];

    vector<Node> heap;
    heap.reserve((size_t)min<ll>(k + 4, 2000005));
    auto push = [&](Node x) {
        heap.push_back(x);
        size_t i = heap.size() - 1;
        while (i > 0) {
            size_t p = (i - 1) >> 1;
            if (heap[p].s <= heap[i].s) break;
            swap(heap[p], heap[i]);
            i = p;
        }
    };
    auto pop = [&]() -> Node {
        Node top = heap[0];
        Node last = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            size_t i = 0, sz = heap.size();
            while (true) {
                size_t l = 2 * i + 1;
                if (l >= sz) break;
                size_t r = l + 1;
                size_t best = l;
                if (r < sz && heap[r].s < heap[l].s) best = r;
                if (heap[best].s >= last.s) break;
                heap[i] = heap[best];
                i = best;
            }
            heap[i] = last;
        }
        return top;
    };

    ll curSum = base;
    ll cnt = 1;
    if (k > 1) {
        if (m < n) push({base + w[m] - w[m - 1], m - 1, m, n});
        while (cnt < k) {
            Node cur = pop();
            cnt++;
            curSum = cur.s;
            if (cnt == k) break;
            int fs = cur.fs, v = cur.v, ww = cur.w;
            if (fs > 0) push({cur.s + w[fs] - w[fs - 1], fs - 1, fs, v});
            if (v + 1 < ww) push({cur.s + w[v + 1] - w[v], fs, v + 1, ww});
        }
    }
    printf("%lld\n", -curSum);
    return 0;
}
