#include <bits/stdc++.h>
// Persistent Treap for multiset with versioning
using namespace std;

// Node structure for persistent treap
struct Node {
    int val, pri, sz, cnt;
    Node *l, *r;
    Node(int v) : val(v), pri(rand()), sz(1), cnt(1), l(nullptr), r(nullptr) {}
};

inline int size(Node* t) { return t ? t->sz : 0; }

void upd(Node* t) {
    if (t) t->sz = size(t->l) + size(t->r) + t->cnt;
}

// Copy node for persistence
Node* clone(Node* t) {
    if (!t) return nullptr;
    Node* res = new Node(*t);
    return res;
}

// Split treap into <=key and >key
void split(Node* t, int key, Node*& l, Node*& r) {
    if (!t) { l = r = nullptr; return; }
    t = clone(t);
    if (key < t->val) {
        split(t->l, key, l, t->l);
        r = t;
    } else {
        split(t->r, key, t->r, r);
        l = t;
    }
    upd(t);
}

// Merge two treaps
Node* merge(Node* l, Node* r) {
    if (!l || !r) return l ? l : r;
    if (l->pri > r->pri) {
        l = clone(l);
        l->r = merge(l->r, r);
        upd(l);
        return l;
    } else {
        r = clone(r);
        r->l = merge(l, r->l);
        upd(r);
        return r;
    }
}

// Insert x into treap t
Node* insert(Node* t, int x) {
    Node *l, *r;
    split(t, x, l, r);
    Node *ml, *mr;
    split(l, x-1, ml, mr);
    if (mr) {
        mr = clone(mr);
        mr->cnt++;
        upd(mr);
    } else {
        mr = new Node(x);
    }
    return merge(merge(ml, mr), r);
}

// Erase one x from treap t
Node* erase(Node* t, int x) {
    Node *l, *r;
    split(t, x, l, r);
    Node *ml, *mr;
    split(l, x-1, ml, mr);
    if (mr) {
        mr = clone(mr);
        if (mr->cnt > 1) {
            mr->cnt--;
            upd(mr);
            l = merge(ml, mr);
        } else {
            // delete mr;
            l = ml;
        }
    } else {
        l = ml;
    }
    return merge(l, r);
}

// Get rank of x (number of elements < x) + 1
int get_rank(Node* t, int x) {
    if (!t) return 1;
    if (x < t->val) {
        return get_rank(t->l, x);
    } else if (x > t->val) {
        return size(t->l) + t->cnt + get_rank(t->r, x);
    } else {
        return size(t->l) + 1;
    }
}

// Get value with rank k (1-based)
int get_kth(Node* t, int k) {
    if (!t) return -1;
    if (size(t->l) >= k) return get_kth(t->l, k);
    if (size(t->l) + t->cnt >= k) return t->val;
    return get_kth(t->r, k - size(t->l) - t->cnt);
}

// Get predecessor of x (max < x)
int get_pre(Node* t, int x) {
    int res = INT_MIN;
    while (t) {
        if (t->val < x) {
            res = t->val;
            t = t->r;
        } else {
            t = t->l;
        }
    }
    return res == INT_MIN ? -(1<<31) + 1 : res;
}

// Get successor of x (min > x)
int get_suc(Node* t, int x) {
    int res = INT_MAX;
    while (t) {
        if (t->val > x) {
            res = t->val;
            t = t->l;
        } else {
            t = t->r;
        }
    }
    return res == INT_MAX ? (1<<31) - 1 : res;
}

const int MAXN = 500005;
Node* roots[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    roots[0] = nullptr;
    for (int i = 1; i <= n; ++i) {
        int v, opt, x;
        cin >> v >> opt >> x;
        Node* rt = roots[v];
        if (opt == 1) {
            roots[i] = insert(rt, x);
        } else if (opt == 2) {
            roots[i] = erase(rt, x);
        } else if (opt == 3) {
            cout << get_rank(rt, x) << '\n';
            roots[i] = rt;
        } else if (opt == 4) {
            cout << get_kth(rt, x) << '\n';
            roots[i] = rt;
        } else if (opt == 5) {
            cout << get_pre(rt, x) << '\n';
            roots[i] = rt;
        } else if (opt == 6) {
            cout << get_suc(rt, x) << '\n';
            roots[i] = rt;
        }
    }
    return 0;
}
