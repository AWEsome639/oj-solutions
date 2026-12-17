#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int MAXN = 100000 + 5;

int ch[MAXN][2], fa[MAXN], sz[MAXN], vir[MAXN];
bool rev[MAXN];
int stk[MAXN];

inline bool isroot(int x) {
    int f = fa[x];
    return f == 0 || (ch[f][0] != x && ch[f][1] != x);
}
inline void pushup(int x) {
    sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + vir[x] + 1;
}
inline void pushrev(int x) {
    if (!x) return;
    swap(ch[x][0], ch[x][1]);
    rev[x] = !rev[x];
}
inline void pushdown(int x) {
    if (rev[x]) {
        pushrev(ch[x][0]);
        pushrev(ch[x][1]);
        rev[x] = false;
    }
}
void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    int w = ch[x][k ^ 1];
    if (!isroot(y)) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    ch[y][k] = w;
    if (w) fa[w] = y;
    pushup(y);
    pushup(x);
}
void splay(int x) {
    int top = 0, y = x;
    stk[top++] = y;
    while (!isroot(y)) {
        y = fa[y];
        stk[top++] = y;
    }
    while (top) pushdown(stk[--top]);
    while (!isroot(x)) {
        int y2 = fa[x], z = fa[y2];
        if (!isroot(y2)) {
            if ((ch[y2][0] == x) ^ (ch[z][0] == y2)) rotate(x);
            else rotate(y2);
        }
        rotate(x);
    }
}
void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        vir[x] += sz[ch[x][1]] - sz[y];
        ch[x][1] = y;
        pushup(x);
    }
}
void makeroot(int x) {
    access(x);
    splay(x);
    pushrev(x);
}
void link(int x, int y) {
    makeroot(x);
    access(y);
    splay(y);
    fa[x] = y;
    vir[y] += sz[x];
    pushup(y);
}

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    for (int i = 1; i <= N; ++i) {
        sz[i] = 1;
        vir[i] = 0;
        ch[i][0] = ch[i][1] = fa[i] = 0;
        rev[i] = false;
    }
    char buf[4];
    while (Q--) {
        int x, y;
        scanf("%s %d %d", buf, &x, &y);
        if (buf[0] == 'A') {
            link(x, y);
        } else {
            makeroot(x);
            access(y);
            splay(y);
            long long sx = sz[x];
            long long sy = sz[y];
            printf("%lld\n", sx * (sy - sx));
        }
    }
    return 0;
}
