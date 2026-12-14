#include <bits/stdc++.h>
using namespace std;
int L;
vector<int> da, db, d;
struct Node { int out0, out1; };
vector<Node> tr;
Node mergeNode(const Node &lc, const Node &rc) {
    Node res;
    res.out0 = (lc.out0 ? rc.out1 : rc.out0);
    res.out1 = (lc.out1 ? rc.out1 : rc.out0);
    return res;
}
void build(int p, int l, int r) {
    if (l == r) {
        tr[p].out0 = (d[l] >= 10) ? 1 : 0;
        tr[p].out1 = (d[l] + 1 >= 10) ? 1 : 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    tr[p] = mergeNode(tr[p << 1], tr[p << 1 | 1]);
}
void update(int p, int l, int r, int pos) {
    if (l == r) {
        tr[p].out0 = (d[l] >= 10) ? 1 : 0;
        tr[p].out1 = (d[l] + 1 >= 10) ? 1 : 0;
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) update(p << 1, l, mid, pos);
    else update(p << 1 | 1, mid + 1, r, pos);
    tr[p] = mergeNode(tr[p << 1], tr[p << 1 | 1]);
}
int query(int p, int l, int r, int ql, int qr, int cin) {
    if (ql > qr) return cin;
    if (ql <= l && r <= qr) return (cin ? tr[p].out1 : tr[p].out0);
    int mid = (l + r) >> 1;
    int midCarry = cin;
    if (ql <= mid) midCarry = query(p << 1, l, mid, ql, qr, cin);
    if (qr > mid) return query(p << 1 | 1, mid + 1, r, ql, qr, midCarry);
    return midCarry;
}
int main() {
    int n, z;
    scanf("%d %d", &n, &z);
    L = n - 1;
    char buf[100005];
    scanf("%s", buf); string A = buf;
    scanf("%s", buf); string B = buf;
    da.assign(L + 2, 0);
    db.assign(L + 2, 0);
    d.assign(L + 2, 0);
    for (int i = 1; i <= L; i++) {
        int idx = L - i;
        da[i] = A[idx] - '0';
        db[i] = B[idx] - '0';
        d[i] = da[i] + db[i];
    }
    tr.assign(4 * L + 5, Node());
    if (L >= 1) build(1, 1, L);
    while (z--) {
        char op[2];
        scanf("%s", op);
        if (op[0] == 'S') {
            int i;
            scanf("%d", &i);
            int carry = query(1, 1, L, 1, i - 1, 0);
            printf("%d\n", (d[i] + carry) % 10);
        } else if (op[0] == 'W') {
            int i, c;
            scanf("%d %d", &i, &c);
            da[i] = c;
            d[i] = da[i] + db[i];
            update(1, 1, L, i);
        } else {
            int i, c;
            scanf("%d %d", &i, &c);
            db[i] = c;
            d[i] = da[i] + db[i];
            update(1, 1, L, i);
        }
    }
    return 0;
}
// Time: O((n+z) log n), Memory: O(n)
