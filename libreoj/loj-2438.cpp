#include <bits/stdc++.h>
#define ll long long
#define L(x) t[x].l
#define R(x) t[x].r
#define mid (l+r>>1)
#define lc x<<1,l,mid
#define rc x<<1|1,mid+1,r
#define rep(x,y,z) for(int x=(y);x<=(z);x++)
#define per(x,y,z) for(int x=(y);x>=(z);x--)
#define repn(x) rep(x,1,n)
#define repm(x) rep(x,1,m)
#define pb push_back
#define Pi pair<int,int>
using namespace std;

const int N = 200005, MM = N * 2, inf = (1LL << 30) - 1;
mt19937 rd(20080626);
int n, m, k, tot;

inline int idl(int x) { return x; }
inline int idr(int x) { return x + tot; }

struct node { int x, y, id, ty; } a[N << 1];
map<Pi, int> P;
int nxt[N << 1], pre[N << 1], root[N << 1];

struct seg { int mx, id; } xd[N << 2];

inline void getup(int x) {
    xd[x] = xd[x << 1].mx >= xd[x << 1 | 1].mx ? xd[x << 1] : xd[x << 1 | 1];
}
inline void modify(int x, int l, int r, int p, int k) {
    if (l == r) { xd[x] = {k, l}; return; }
    if (p <= mid) modify(lc, p, k); else modify(rc, p, k);
    getup(x);
}

struct fhq {
    int l, r, key, siz, sm, p, k, mp, f, le, lp;
} t[MM];
int cnt;

inline void create(int id, int ty, int ex) {
    if (a[id].ty > 0) t[id + ty * tot] = {0, 0, (int)rd(), 1, 1, 1, 1, 1, 0, ex, ex};
    else t[id + ty * tot] = {0, 0, (int)rd(), 1, 0, inf, 0, inf, 0, ex, ex};
}
inline void Getup(int x) {
    t[L(x)].f = t[R(x)].f = x;
    t[x].siz = t[L(x)].siz + t[R(x)].siz + 1;
    t[x].sm = t[L(x)].sm + t[R(x)].sm + t[x].k;
    t[x].mp = min({t[L(x)].mp, t[L(x)].siz + t[x].p, t[L(x)].siz + 1 + t[R(x)].mp});
    t[x].le = min({t[L(x)].le, t[L(x)].siz + t[x].lp, t[L(x)].siz + 1 + t[R(x)].le});
}
inline Pi split(int x, int k) {
    if (!x) return {0, 0};
    t[x].f = 0;
    if (k <= t[L(x)].siz) {
        Pi now = split(L(x), k);
        L(x) = now.second; Getup(x); t[now.first].f = 0;
        return {now.first, x};
    }
    Pi now = split(R(x), k - t[L(x)].siz - 1);
    R(x) = now.first; Getup(x); t[now.second].f = 0;
    return {x, now.second};
}
inline int merge(int x, int y) {
    t[x].f = t[y].f = 0;
    if (!x || !y) return x | y;
    if (t[x].key < t[y].key) return L(y) = merge(x, L(y)), Getup(y), y;
    return R(x) = merge(R(x), y), Getup(x), x;
}
inline int getrt(int x) { int nw = x; while (t[nw].f) nw = t[nw].f; return nw; }
inline int getps(int x) {
    int ans = 1 + t[L(x)].siz;
    while (t[x].f) {
        if (x == R(t[x].f)) ans += t[L(t[x].f)].siz + 1;
        x = t[x].f;
    }
    return ans;
}
int st[MM], tp;
map<int, int> Q[20005];
bool v[MM];

inline int getid(int x) { return !Q[x].size() ? 0 : (*Q[x].begin()).second; }

inline void build(int s) {
    tp = 0;
    while (s) { st[++tp] = s; s = nxt[s]; }
    int rt = st[1];
    rep(i, 2, tp) rt = merge(rt, st[i]);
    rep(i, 1, tp) if (v[st[i]]) { modify(1, 1, n, a[st[i]].y, tp - i + 1); return; }
}
inline int getr(int x) { while (R(x)) x = R(x); return x; }
inline int getl(int x) { while (L(x)) x = L(x); return x; }

inline int got(int rt) {
    if (!rt) return rt;
    int fir = t[rt].mp;
    if (fir > t[rt].siz) return rt;
    Pi now = split(rt, fir);
    st[++tp] = getr(now.first);
    if (st[tp] > tot) st[tp] -= tot;
    return merge(now.first, got(now.second));
}
inline void del(int rt) {
    if (!rt) return;
    int x = t[rt].le;
    if (x > t[rt].siz) return;
    Pi now = split(rt, x);
    modify(1, 1, n, a[getr(now.first)].y, 0);
    merge(now.first, now.second);
}
inline void ins(int rt) {
    if (!rt) return;
    int x = t[rt].le;
    if (x > t[rt].siz) return;
    Pi now = split(rt, x - 1);
    int y = getl(now.second);
    if (y > tot) y -= tot;
    modify(1, 1, n, a[y].y, t[now.second].sm);
    merge(now.first, now.second);
}
inline void Clear(int x, int rt) {
    int ps = getps(x);
    Pi A = split(rt, ps - 1), B = split(A.second, 1);
    t[x].k = t[x].sm = 0; t[x].le = t[x].lp = t[x].mp = t[x].p = inf;
    merge(A.first, merge(B.first, B.second));
}
inline void Update(int x) {
    if (!x) return;
    int rt = getrt(x), ps = getps(x);
    del(rt);
    Pi A = split(rt, ps - 1), B = split(A.second, 1);
    t[x].k = t[x].sm = t[x].le = t[x].lp = t[x].mp = t[x].p = 1;
    merge(A.first, merge(B.first, B.second));
}
inline void Delete(int x) {
    int pid = getid(a[x].y), nid;
    v[x] = v[x + tot] = 0; Q[a[x].y].erase(a[x].x); nid = getid(a[x].y);
    if (a[x].y <= n / 2 && nid) nid += tot;
    int rtl = getrt(x), rtr = getrt(x + tot);
    del(rtl); del(rtr); Clear(x, rtl); Clear(x + tot, rtr);
    if (pid == x) Update(nid);
    if (a[x].y != 1 && a[x].y != n) {
        int psl = getps(x), psr = getps(x + tot);
        Pi A = split(rtl, psl - 1), B = split(rtr, psr - 1);
        rtl = merge(A.first, B.second); rtr = merge(B.first, A.second);
    }
    ins(rtl); ins(rtr);
    if (pid == x) { if (nid) ins(getrt(nid)); }
}
inline void solve(int s) {
    if (a[s].y <= n / 2) s += tot;
    tp = 0;
    int rt = getrt(s), ps = getps(s);
    Pi now = split(rt, ps - 1);
    now.second = got(now.second);
    rt = merge(now.first, now.second);
    rep(i, 1, tp) {
        int x = st[i];
        a[x].ty--;
        if (!a[x].ty) Delete(x);
    }
}
vector<int> p[N];

inline bool cmp(int x, int y) {
    if (x > tot) x -= tot; if (y > tot) y -= tot;
    return a[x].x < a[y].x;
}

int main() {
    scanf("%d%d%d", &n, &m, &k);
    t[0].p = t[0].mp = t[0].le = t[0].lp = inf;
    repm(i) {
        int x, y; scanf("%d%d", &x, &y);
        P[{x, y}]++;
    }
    repm(i) modify(1, 1, n, i, 0);
    for (auto y : P) {
        tot++;
        a[tot] = {y.first.first, y.first.second, tot, y.second};
        Q[a[tot].y][a[tot].x] = tot;
    }
    repn(i) {
        int id = getid(i);
        if (!id) continue;
        if (i <= n / 2) v[idr(id)] = 1;
        else v[idl(id)] = 1;
    }
    rep(i, 1, tot) {
        if (a[i].y != 1) p[(a[i].x + a[i].y - 1) % (n * 2 - 2)].pb(i);
        if (a[i].y != n) p[((a[i].x - a[i].y + 1) % (n * 2 - 2) + n * 2 - 2) % (n * 2 - 2)].pb(i + tot);
    }
    rep(i, 1, tot) a[i + tot] = a[i];
    rep(i, 0, n * 2 - 3) {
        sort(p[i].begin(), p[i].end(), cmp);
        int siz = p[i].size();
        rep(j, 0, siz - 2) {
            int y = p[i][j + 1];
            if (a[p[i][j + 1]].y != 1 && a[p[i][j + 1]].y != n) y += y <= tot ? tot : -tot;
            nxt[p[i][j]] = y; pre[y] = p[i][j];
        }
    }
    rep(i, 1, tot) create(i, 0, v[i] ? 1 : inf), create(i, 1, v[i + tot] ? 1 : inf);
    rep(i, 1, tot * 2) if (!pre[i]) build(i);
    int sum = 0;
    while (k--) {
        printf("%d %d\n", xd[1].id, xd[1].mx);
        sum += xd[1].mx;
        if (xd[1].mx >= 1) solve(getid(xd[1].id));
    }
    printf("%d\n", sum);
    return 0;
}
