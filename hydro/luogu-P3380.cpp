#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int INF = 2147483647;

int n, m;
int a[MAXN];

struct Node {
    int val, sz, prio;
    Node *l, *r;
    Node(int v) : val(v), sz(1), prio(rand()), l(nullptr), r(nullptr) {}
};

int getSize(Node* t) {
    return t ? t->sz : 0;
}

void upd(Node* t) {
    if (t) t->sz = 1 + getSize(t->l) + getSize(t->r);
}

void split(Node* t, int key, Node*& l, Node*& r) {
    if (!t) { l = r = nullptr; return; }
    if (t->val < key) {
        split(t->r, key, t->r, r);
        l = t;
    } else {
        split(t->l, key, l, t->l);
        r = t;
    }
    upd(t);
}

void splitBySize(Node* t, int k, Node*& l, Node*& r) {
    if (!t) { l = r = nullptr; return; }
    if (getSize(t->l) >= k) {
        splitBySize(t->l, k, l, t->l);
        r = t;
    } else {
        splitBySize(t->r, k - getSize(t->l) - 1, t->r, r);
        l = t;
    }
    upd(t);
}

Node* merge(Node* l, Node* r) {
    if (!l || !r) return l ? l : r;
    if (l->prio < r->prio) {
        l->r = merge(l->r, r);
        upd(l);
        return l;
    } else {
        r->l = merge(l, r->l);
        upd(r);
        return r;
    }
}

void insert(Node*& root, int val) {
    Node *l, *r;
    split(root, val, l, r);
    root = merge(merge(l, new Node(val)), r);
}

void erase(Node*& root, int val) {
    Node *l, *mid, *r;
    split(root, val, l, r);
    split(r, val + 1, mid, r);
    if (mid) {
        Node* tmp = mid;
        mid = merge(tmp->l, tmp->r);
        delete tmp;
    }
    root = merge(merge(l, mid), r);
}

int countLess(Node* root, int val) {
    if (!root) return 0;
    if (root->val < val) return getSize(root->l) + 1 + countLess(root->r, val);
    else return countLess(root->l, val);
}

int kth(Node* root, int k) {
    int left = getSize(root->l);
    if (k <= left) return kth(root->l, k);
    if (k == left + 1) return root->val;
    return kth(root->r, k - left - 1);
}

int pre(Node* root, int val) {
    int res = -INF;
    while (root) {
        if (root->val < val) {
            res = root->val;
            root = root->r;
        } else {
            root = root->l;
        }
    }
    return res;
}

int suc(Node* root, int val) {
    int res = INF;
    while (root) {
        if (root->val > val) {
            res = root->val;
            root = root->l;
        } else {
            root = root->r;
        }
    }
    return res;
}

struct SegTree {
    Node* tree[MAXN * 4];
    void build(int node, int l, int r) {
        tree[node] = nullptr;
        for (int i = l; i <= r; i++) insert(tree[node], a[i]);
        if (l == r) return;
        int mid = (l + r) / 2;
        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);
    }
    void update(int node, int l, int r, int pos, int old, int nw) {
        erase(tree[node], old);
        insert(tree[node], nw);
        if (l == r) return;
        int mid = (l + r) / 2;
        if (pos <= mid) update(node * 2, l, mid, pos, old, nw);
        else update(node * 2 + 1, mid + 1, r, pos, old, nw);
    }
    int queryRank(int node, int l, int r, int ql, int qr, int val) {
        if (ql <= l && r <= qr) return countLess(tree[node], val);
        int mid = (l + r) / 2;
        int res = 0;
        if (ql <= mid) res += queryRank(node * 2, l, mid, ql, qr, val);
        if (qr > mid) res += queryRank(node * 2 + 1, mid + 1, r, ql, qr, val);
        return res;
    }
    int queryKth(int ql, int qr, int k) {
        int lo = 0, hi = 100000000;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            int cnt = queryRank(1, 1, n, ql, qr, mid + 1);
            if (cnt >= k) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
    int queryPre(int node, int l, int r, int ql, int qr, int val) {
        if (ql <= l && r <= qr) return pre(tree[node], val);
        int mid = (l + r) / 2;
        int res = -INF;
        if (ql <= mid) res = max(res, queryPre(node * 2, l, mid, ql, qr, val));
        if (qr > mid) res = max(res, queryPre(node * 2 + 1, mid + 1, r, ql, qr, val));
        return res;
    }
    int querySuc(int node, int l, int r, int ql, int qr, int val) {
        if (ql <= l && r <= qr) return suc(tree[node], val);
        int mid = (l + r) / 2;
        int res = INF;
        if (ql <= mid) res = min(res, querySuc(node * 2, l, mid, ql, qr, val));
        if (qr > mid) res = min(res, querySuc(node * 2 + 1, mid + 1, r, ql, qr, val));
        return res;
    }
} seg;

int main() {
    srand(time(0));
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    seg.build(1, 1, n);
    while (m--) {
        int opt;
        scanf("%d", &opt);
        if (opt == 1) {
            int l, r, k;
            scanf("%d %d %d", &l, &r, &k);
            int rank = seg.queryRank(1, 1, n, l, r, k) + 1;
            printf("%d\n", rank);
        } else if (opt == 2) {
            int l, r, k;
            scanf("%d %d %d", &l, &r, &k);
            printf("%d\n", seg.queryKth(l, r, k));
        } else if (opt == 3) {
            int pos, k;
            scanf("%d %d", &pos, &k);
            seg.update(1, 1, n, pos, a[pos], k);
            a[pos] = k;
        } else if (opt == 4) {
            int l, r, k;
            scanf("%d %d %d", &l, &r, &k);
            printf("%d\n", seg.queryPre(1, 1, n, l, r, k));
        } else {
            int l, r, k;
            scanf("%d %d %d", &l, &r, &k);
            printf("%d\n", seg.querySuc(1, 1, n, l, r, k));
        }
    }
    return 0;
}
