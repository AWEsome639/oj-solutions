#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const int MAXN = 200005;
const ull BASE = 131;

ull pw[MAXN];

struct Node {
    int ch, pri, sz;
    ull h;
    Node *l, *r;
    Node(int c) : ch(c), pri(rand()), sz(1), h(c), l(nullptr), r(nullptr) {}
};

int sz(Node* t) { return t ? t->sz : 0; }

void pull(Node* t) {
    if (!t) return;
    t->sz = 1 + sz(t->l) + sz(t->r);
    t->h = 0;
    if (t->l) t->h = t->l->h * pw[1 + sz(t->r)];
    t->h += (ull)(t->ch) * pw[sz(t->r)];
    if (t->r) t->h += t->r->h;
}

void split(Node* t, int k, Node*& a, Node*& b) {
    if (!t) { a = b = nullptr; return; }
    if (sz(t->l) + 1 <= k) {
        a = t;
        split(t->r, k - sz(t->l) - 1, a->r, b);
        pull(a);
    } else {
        b = t;
        split(t->l, k, a, b->l);
        pull(b);
    }
}

Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->pri > b->pri) {
        a->r = merge(a->r, b);
        pull(a);
        return a;
    } else {
        b->l = merge(a, b->l);
        pull(b);
        return b;
    }
}

ull rangeHash(Node*& root, int l, int r) {
    Node *A, *B, *C;
    split(root, l - 1, A, B);
    split(B, r - l + 1, B, C);
    ull res = B ? B->h : 0;
    root = merge(A, merge(B, C));
    return res;
}

int main() {
    srand(12345);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    pw[0] = 1;
    for (int i = 1; i < MAXN; ++i) pw[i] = pw[i - 1] * BASE;

    string s;
    cin >> s;
    Node* root = nullptr;
    for (int i = 0; i < (int)s.size(); ++i)
        root = merge(root, new Node(s[i] - 'a' + 1));

    int M;
    cin >> M;
    while (M--) {
        char op;
        cin >> op;
        if (op == 'Q') {
            int x, y;
            cin >> x >> y;
            int n = sz(root);
            int hi = min(n - x + 1, n - y + 1);
            int lo = 0;
            while (lo < hi) {
                int mid = (lo + hi + 1) / 2;
                ull hx = rangeHash(root, x, x + mid - 1);
                ull hy = rangeHash(root, y, y + mid - 1);
                if (hx == hy) lo = mid; else hi = mid - 1;
            }
            cout << lo << '\n';
        } else if (op == 'R') {
            int x; char d;
            cin >> x >> d;
            Node *A, *B, *C;
            split(root, x - 1, A, B);
            split(B, 1, B, C);
            if (B) { B->ch = d - 'a' + 1; pull(B); }
            root = merge(A, merge(B, C));
        } else { // I
            int x; char d;
            cin >> x >> d;
            Node *A, *B;
            split(root, x, A, B);
            root = merge(merge(A, new Node(d - 'a' + 1)), B);
        }
    }
    return 0;
}
// Time: O(M log^2 L), Memory: O(L)
