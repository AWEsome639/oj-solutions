#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 10000 + 5;
int ch[MAXN][2], fa[MAXN];
bool revTag[MAXN];
int stk[MAXN];
bool isRoot(int x) {
    int f = fa[x];
    return f == 0 || (ch[f][0] != x && ch[f][1] != x);
}
void pushRev(int x) {
    if (!x) return;
    swap(ch[x][0], ch[x][1]);
    revTag[x] ^= 1;
}
void pushDown(int x) {
    if (revTag[x]) {
        pushRev(ch[x][0]);
        pushRev(ch[x][1]);
        revTag[x] = false;
    }
}
void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    int w = ch[x][k ^ 1];
    if (!isRoot(y)) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][k ^ 1] = y; fa[y] = x;
    ch[y][k] = w; if (w) fa[w] = y;
}
void splay(int x) {
    int top = 0, y = x;
    stk[top++] = y;
    while (!isRoot(y)) { y = fa[y]; stk[top++] = y; }
    while (top > 0) pushDown(stk[--top]);
    while (!isRoot(x)) {
        int y = fa[x], z = fa[y];
        if (!isRoot(y)) {
            if ((ch[y][0] == x) ^ (ch[z][0] == y)) rotate(x);
            else rotate(y);
        }
        rotate(x);
    }
}
void access(int x) {
    for (int y = 0; x; x = fa[y = x]) {
        splay(x);
        ch[x][1] = y;
    }
}
void makeRoot(int x) {
    access(x);
    splay(x);
    pushRev(x);
}
int findRoot(int x) {
    access(x);
    splay(x);
    while (true) {
        pushDown(x);
        if (!ch[x][0]) break;
        x = ch[x][0];
    }
    splay(x);
    return x;
}
void link(int x, int y) {
    makeRoot(x);
    if (findRoot(y) != x) fa[x] = y;
}
void cut(int x, int y) {
    makeRoot(x);
    access(y);
    splay(y);
    if (ch[y][0] == x) {
        ch[y][0] = 0;
        fa[x] = 0;
    }
}
bool connected(int x, int y) {
    if (x == y) return true;
    makeRoot(x);
    return findRoot(y) == x;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    for (int i = 0; i < m; i++) {
        string op; int u, v;
        cin >> op >> u >> v;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        if (op[0] == 'C') link(u, v);
        else if (op[0] == 'D') cut(u, v);
        else {
            cout << (connected(u, v) ? "Yes\n" : "No\n");
        }
    }
    return 0;
}
