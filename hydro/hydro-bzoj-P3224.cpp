#include <bits/stdc++.h>
using namespace std;
struct Node {
    long long val;
    int lc, rc, sz, cnt;
    unsigned pri;
};
vector<Node> tr;
int newNode(long long val) {
    Node nd;
    nd.val = val; nd.lc = nd.rc = 0; nd.sz = 1; nd.cnt = 1;
    nd.pri = (unsigned)rand() * 32768u + (unsigned)rand();
    tr.push_back(nd);
    return (int)tr.size() - 1;
}
int sz(int t) { return t ? tr[t].sz : 0; }
void pushup(int t) { tr[t].sz = sz(tr[t].lc) + sz(tr[t].rc) + tr[t].cnt; }
void split(int t, long long key, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    if (tr[t].val < key) {
        a = t;
        split(tr[t].rc, key, tr[t].rc, b);
        pushup(a);
    } else {
        b = t;
        split(tr[t].lc, key, a, tr[t].lc);
        pushup(b);
    }
}
int mergeTreap(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (tr[a].pri > tr[b].pri) {
        tr[a].rc = mergeTreap(tr[a].rc, b);
        pushup(a);
        return a;
    } else {
        tr[b].lc = mergeTreap(a, tr[b].lc);
        pushup(b);
        return b;
    }
}
long long countLess(int t, long long x) {
    long long res = 0;
    while (t) {
        if (tr[t].val < x) {
            res += sz(tr[t].lc) + tr[t].cnt;
            t = tr[t].rc;
        } else t = tr[t].lc;
    }
    return res;
}
long long kth(int t, long long k) {
    while (t) {
        long long ls = sz(tr[t].lc);
        if (k <= ls) t = tr[t].lc;
        else if (k <= ls + tr[t].cnt) return tr[t].val;
        else { k -= ls + tr[t].cnt; t = tr[t].rc; }
    }
    return 0;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    srand(1234567);
    tr.reserve(100005);
    tr.push_back(Node());
    tr[0].lc = tr[0].rc = 0; tr[0].sz = 0; tr[0].cnt = 0; tr[0].val = 0; tr[0].pri = 0;
    int n;
    if (!(cin >> n)) return 0;
    int root = 0;
    for (int i = 0; i < n; i++) {
        int opt; long long x;
        cin >> opt >> x;
        if (opt == 1) {
            int a, b, m, c;
            split(root, x, a, b);
            split(b, x + 1, m, c);
            if (m) tr[m].cnt++;
            else m = newNode(x);
            pushup(m);
            root = mergeTreap(mergeTreap(a, m), c);
        } else if (opt == 2) {
            int a, b, m, c;
            split(root, x, a, b);
            split(b, x + 1, m, c);
            if (m) {
                tr[m].cnt--;
                if (tr[m].cnt == 0) m = 0;
                else pushup(m);
            }
            root = mergeTreap(mergeTreap(a, m), c);
        } else if (opt == 3) {
            cout << countLess(root, x) + 1 << "\n";
        } else if (opt == 4) {
            cout << kth(root, x) << "\n";
        } else if (opt == 5) {
            int t = root; long long ans = -2147483648LL;
            while (t) {
                if (tr[t].val < x) { ans = tr[t].val; t = tr[t].rc; }
                else t = tr[t].lc;
            }
            cout << ans << "\n";
        } else if (opt == 6) {
            int t = root; long long ans = 2147483648LL;
            while (t) {
                if (tr[t].val > x) { ans = tr[t].val; t = tr[t].lc; }
                else t = tr[t].rc;
            }
            cout << ans << "\n";
        }
    }
    return 0;
}
