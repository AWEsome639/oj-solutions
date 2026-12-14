#include <bits/stdc++.h>
using namespace std;
const int MAXX = 39989;
struct Line {
    double k, b;
    int id;
    bool empty() const { return id == 0; }
    double eval(int x) const { return k * x + b; }
};
Line tree[MAXX * 4 + 5];
int better(const Line& a, const Line& b, int x) {
    if (a.empty()) return -1;
    if (b.empty()) return 1;
    double va = a.eval(x), vb = b.eval(x);
    if (va != vb) return va > vb ? 1 : -1;
    return a.id < b.id ? 1 : -1;
}
void insert(int node, int l, int r, Line nl) {
    int mid = (l + r) / 2;
    if (better(nl, tree[node], mid) > 0) swap(tree[node], nl);
    if (l == r) return;
    if (better(nl, tree[node], l) > 0) insert(node*2, l, mid, nl);
    else if (better(nl, tree[node], r) > 0) insert(node*2+1, mid+1, r, nl);
}
void insertSeg(int node, int l, int r, int ql, int qr, Line nl) {
    if (ql <= l && r <= qr) { insert(node, l, r, nl); return; }
    int mid = (l + r) / 2;
    if (ql <= mid) insertSeg(node*2, l, mid, ql, qr, nl);
    if (qr > mid) insertSeg(node*2+1, mid+1, r, ql, qr, nl);
}
pair<double,int> query(int node, int l, int r, int x) {
    pair<double,int> res = {-1e18, 0};
    if (!tree[node].empty()) res = {tree[node].eval(x), tree[node].id};
    if (l == r) return res;
    int mid = (l + r) / 2;
    auto sub = (x <= mid) ? query(node*2,l,mid,x) : query(node*2+1,mid+1,r,x);
    if (sub.first > res.first || (sub.first == res.first && sub.second < res.second)) res = sub;
    return res;
}
int main() {
    int n;
    scanf("%d", &n);
    int last = 0, segId = 0;
    while (n--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int x0,y0,x1,y1;
            scanf("%d %d %d %d", &x0,&y0,&x1,&y1);
            x0 = (x0 + last - 1) % 39989 + 1;
            x1 = (x1 + last - 1) % 39989 + 1;
            y0 = (y0 + last - 1) % 1000000000 + 1;
            y1 = (y1 + last - 1) % 1000000000 + 1;
            if (x0 > x1) { swap(x0,x1); swap(y0,y1); }
            Line nl; nl.id = ++segId;
            if (x0 == x1) {
                nl.k = 0; nl.b = max(y0,y1);
                insertSeg(1,1,MAXX,x0,x0,nl);
            } else {
                nl.k = (double)(y1-y0)/(x1-x0);
                nl.b = y0 - nl.k * x0;
                insertSeg(1,1,MAXX,x0,x1,nl);
            }
        } else {
            int k;
            scanf("%d", &k);
            k = (k + last - 1) % 39989 + 1;
            auto res = query(1,1,MAXX,k);
            last = res.second;
            printf("%d\n", res.second);
        }
    }
    return 0;
}
// Time: O(n log^2 MAXX), Memory: O(MAXX)
