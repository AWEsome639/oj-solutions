#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
static const int MAXN = 260005;
struct Node {
    int l, r, sz;
    uint32_t pri;
    int ch;
    ull h;
} tr[MAXN];
int nodeCnt = 0;
ull pwBase[MAXN];
static const ull BASE = 11995408973635179863ULL;
static uint64_t rngState = 88172645463325252ULL;
static uint64_t xorshift64() {
    uint64_t x = rngState;
    x ^= x << 7; x ^= x >> 9; x ^= x << 8;
    rngState = x;
    return x;
}
inline int sz(int x) { return x ? tr[x].sz : 0; }
inline ull hh(int x) { return x ? tr[x].h : 0; }
inline void pull(int x) {
    int ls = tr[tr[x].l].sz, rs = tr[tr[x].r].sz;
    tr[x].sz = ls + 1 + rs;
    tr[x].h = hh(tr[x].l) * pwBase[1 + rs] + (ull)(tr[x].ch + 1) * pwBase[rs] + hh(tr[x].r);
}
inline int newNode(int ch) {
    ++nodeCnt;
    tr[nodeCnt].l = tr[nodeCnt].r = 0;
    tr[nodeCnt].sz = 1;
    tr[nodeCnt].pri = (uint32_t)xorshift64();
    tr[nodeCnt].ch = ch;
    tr[nodeCnt].h = (ull)(ch + 1);
    return nodeCnt;
}
void split(int t, int k, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    if (tr[tr[t].l].sz >= k) {
        split(tr[t].l, k, a, tr[t].l);
        b = t; pull(b);
    } else {
        split(tr[t].r, k - tr[tr[t].l].sz - 1, tr[t].r, b);
        a = t; pull(a);
    }
}
int mergeTreap(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (tr[a].pri > tr[b].pri) {
        tr[a].r = mergeTreap(tr[a].r, b);
        pull(a);
        return a;
    } else {
        tr[b].l = mergeTreap(a, tr[b].l);
        pull(b);
        return b;
    }
}
ull rangeHash(int t, int l, int r) {
    if (!t || l >= r) return 0;
    if (l == 0 && r == tr[t].sz) return tr[t].h;
    int ls = tr[tr[t].l].sz;
    if (r <= ls) return rangeHash(tr[t].l, l, r);
    if (l > ls) return rangeHash(tr[t].r, l - ls - 1, r - ls - 1);
    ull lh = 0, rh = 0;
    int llen = ls - l;
    if (llen > 0) lh = rangeHash(tr[t].l, l, ls);
    int rlen = r - ls - 1;
    if (rlen > 0) rh = rangeHash(tr[t].r, 0, rlen);
    return lh * pwBase[1 + rlen] + (ull)(tr[t].ch + 1) * pwBase[rlen] + rh;
}
void pointUpdate(int t, int pos, int ch) {
    int ls = tr[tr[t].l].sz;
    if (pos < ls) pointUpdate(tr[t].l, pos, ch);
    else if (pos == ls) tr[t].ch = ch;
    else pointUpdate(tr[t].r, pos - ls - 1, ch);
    pull(t);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    pwBase[0] = 1;
    for (int i = 1; i < MAXN; i++) pwBase[i] = pwBase[i - 1] * BASE;
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string s;
        cin >> s;
        nodeCnt = 0;
        int root = 0;
        for (char c : s) {
            int nd = newNode((unsigned char)c);
            root = mergeTreap(root, nd);
        }
        int Q;
        cin >> Q;
        string outBuf;
        outBuf.reserve(Q * 4);
        for (int qi = 0; qi < Q; qi++) {
            char op;
            cin >> op;
            if (op == 'Q') {
                int i, j;
                cin >> i >> j;
                int len = sz(root);
                int p = i - 1, q = j - 1;
                int maxl = min(len - p, len - q);
                int lo = 0, hi = maxl;
                while (lo < hi) {
                    int mid = (lo + hi + 1) >> 1;
                    ull h1 = rangeHash(root, p, p + mid);
                    ull h2 = rangeHash(root, q, q + mid);
                    if (h1 == h2) lo = mid; else hi = mid - 1;
                }
                outBuf += to_string(lo);
                outBuf.push_back('\n');
            } else if (op == 'R') {
                int i; char c;
                cin >> i >> c;
                pointUpdate(root, i - 1, (unsigned char)c);
            } else if (op == 'I') {
                int i; char c;
                cin >> i >> c;
                int a, b;
                split(root, i, a, b);
                int nd = newNode((unsigned char)c);
                root = mergeTreap(mergeTreap(a, nd), b);
            }
        }
        cout << outBuf;
    }
    return 0;
}
