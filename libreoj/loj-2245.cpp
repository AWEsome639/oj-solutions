#include <bits/stdc++.h>
using namespace std;

const int MAXN = 150005;
int ch[MAXN][2], fa[MAXN];
bool rev[MAXN];
int val[MAXN], mx[MAXN];

bool isRoot(int x) {
    return ch[fa[x]][0] != x && ch[fa[x]][1] != x;
}

void pushup(int x) {
    mx[x] = x;
    if (ch[x][0] && val[mx[ch[x][0]]] > val[mx[x]]) mx[x] = mx[ch[x][0]];
    if (ch[x][1] && val[mx[ch[x][1]]] > val[mx[x]]) mx[x] = mx[ch[x][1]];
}

void pushdown(int x) {
    if (rev[x]) {
        swap(ch[x][0], ch[x][1]);
        if (ch[x][0]) rev[ch[x][0]] ^= 1;
        if (ch[x][1]) rev[ch[x][1]] ^= 1;
        rev[x] = false;
    }
}

void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = ch[y][1] == x;
    if (!isRoot(y)) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    pushup(y);
    pushup(x);
}

void splay(int x) {
    static int stk[MAXN], top;
    top = 0;
    stk[++top] = x;
    for (int y = x; !isRoot(y); y = fa[y]) stk[++top] = fa[y];
    while (top) pushdown(stk[top--]);
    while (!isRoot(x)) {
        int y = fa[x], z = fa[y];
        if (!isRoot(y))
            rotate((ch[y][1] == x) == (ch[z][1] == y) ? y : x);
        rotate(x);
    }
}

void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        ch[x][1] = y;
        pushup(x);
    }
}

void makeroot(int x) {
    access(x);
    splay(x);
    rev[x] ^= 1;
}

int findroot(int x) {
    access(x);
    splay(x);
    while (ch[x][0]) { pushdown(x); x = ch[x][0]; }
    splay(x);
    return x;
}

void split(int x, int y) {
    makeroot(x);
    access(y);
    splay(y);
}

void link(int x, int y) {
    makeroot(x);
    if (findroot(y) != x) fa[x] = y;
}

void cut(int x, int y) {
    split(x, y);
    if (ch[y][0] == x && ch[x][1] == 0) {
        ch[y][0] = 0;
        fa[x] = 0;
        pushup(y);
    }
}

struct Edge {
    int u, v, A, B;
    bool operator<(const Edge& o) const { return A < o.A; }
};

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    vector<Edge> e(m);
    for (int i = 0; i < m; ++i)
        scanf("%d%d%d%d", &e[i].u, &e[i].v, &e[i].A, &e[i].B);
    sort(e.begin(), e.end());
    for (int i = 1; i <= n; ++i) { val[i] = 0; mx[i] = i; }
    int ans = INT_MAX;
    for (int i = 0; i < m; ++i) {
        int u = e[i].u, v = e[i].v, B = e[i].B;
        if (u == v) continue;
        makeroot(u);
        if (findroot(v) != u) {
            int node = n + i + 1;
            val[node] = B; mx[node] = node;
            link(u, node);
            link(node, v);
        } else {
            split(u, v);
            int w = mx[v];
            if (val[w] > B) {
                cut(w, e[w - n - 1].u);
                cut(w, e[w - n - 1].v);
                int node = n + i + 1;
                val[node] = B; mx[node] = node;
                link(u, node);
                link(node, v);
            }
        }
        makeroot(1);
        if (findroot(n) == 1) {
            split(1, n);
            ans = min(ans, e[i].A + val[mx[n]]);
        }
    }
    if (ans == INT_MAX) printf("-1\n");
    else printf("%d\n", ans);
    return 0;
}
// Time: O(M log (N+M)), Memory: O(N+M)
