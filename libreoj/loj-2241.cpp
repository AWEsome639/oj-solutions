#include <bits/stdc++.h>
using namespace std;
struct Node {
    int l, r;
    int sz, val, mn, mx;
    int pri;
    int rev;
} t[100005];
int cnt, root;
int rnd() { static int x = 123456789; x = x * 1103515245 + 12345; return x & 0x7fffffff; }
void pull(int p) {
    t[p].sz = 1 + t[t[p].l].sz + t[t[p].r].sz;
    t[p].mn = t[p].mx = t[p].val;
    if (t[p].l) { t[p].mn = min(t[p].mn, t[t[p].l].mn); t[p].mx = max(t[p].mx, t[t[p].l].mx); }
    if (t[p].r) { t[p].mn = min(t[p].mn, t[t[p].r].mn); t[p].mx = max(t[p].mx, t[t[p].r].mx); }
}
void applyRev(int p) { if (!p) return; swap(t[p].l, t[p].r); t[p].rev ^= 1; }
void push(int p) {
    if (t[p].rev) {
        applyRev(t[p].l); applyRev(t[p].r);
        t[p].rev = 0;
    }
}
int newNode(int v) {
    ++cnt;
    t[cnt].l = t[cnt].r = 0;
    t[cnt].sz = 1; t[cnt].val = t[cnt].mn = t[cnt].mx = v;
    t[cnt].pri = rnd(); t[cnt].rev = 0;
    return cnt;
}
void split(int p, int k, int &a, int &b) {
    if (!p) { a = b = 0; return; }
    push(p);
    if (t[t[p].l].sz + 1 <= k) { a = p; split(t[p].r, k - t[t[p].l].sz - 1, t[p].r, b); pull(a); }
    else { b = p; split(t[p].l, k, a, t[p].l); pull(b); }
}
int merge(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (t[a].pri > t[b].pri) { push(a); t[a].r = merge(t[a].r, b); pull(a); return a; }
    push(b); t[b].l = merge(a, t[b].l); pull(b); return b;
}
int findPos(int p, int target) {
    push(p);
    if (t[p].val == target) return t[t[p].l].sz + 1;
    if (t[p].l && t[t[p].l].mn <= target && target <= t[t[p].l].mx)
        return findPos(t[p].l, target);
    return t[t[p].l].sz + 1 + findPos(t[p].r, target);
}
int main() {
    int n;
    scanf("%d", &n);
    vector<pair<int,int>> v(n);
    for (int i = 0; i < n; i++) { scanf("%d", &v[i].first); v[i].second = i; }
    sort(v.begin(), v.end());
    vector<int> rank(n);
    for (int r = 0; r < n; r++) rank[v[r].second] = r + 1;
    root = 0;
    for (int i = 0; i < n; i++) root = merge(root, newNode(rank[i]));
    for (int i = 1; i <= n; i++) {
        int pos = findPos(root, i);
        printf("%d%c", pos, i == n ? '\n' : ' ');
        int a, b, c, d;
        split(root, i - 1, a, b);
        split(b, pos - (i - 1), c, d);
        applyRev(c);
        root = merge(merge(a, c), d);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
