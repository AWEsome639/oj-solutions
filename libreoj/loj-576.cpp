// LOJ 576 「LibreOJ NOI Round #2」签到游戏
// 前缀和转化：一次询问 [l,r] 知道 s_r - s_{l-1}，等价于连边 (l-1, r)，边权 gcd(B_l..B_r)。
// 要把 0..n 连通 => 最小生成树。经典结论：MST 必含边 (0,n)；其余点 i∈[1,n-1] 连 0 或连 n。
// 记 A(i)=gcd(B_1..B_i)（单调不增），C(i)=gcd(B_{i+1}..B_n)（单调不减），
// 由于 A 不增、C 不减，"连 n 不劣"(C(i)<=A(i)) 的 i 是一个前缀 [1,p]（p 二分求出），
// 答案 = gcd(B_1..B_n) + sum_{i=1..p} C(i) + sum_{i=p+1..n-1} A(i)。
// 线段树维护区间 gcd：点修改 + 下降求 p + 利用 gcd 只有 O(log V) 段变化求两段和。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 100005;
int n, q;
int B[MAXN];
int seg[MAXN << 2];

inline int igcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

void build(int o, int l, int r) {
    if (l == r) { seg[o] = B[l]; return; }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    seg[o] = igcd(seg[o << 1], seg[o << 1 | 1]);
}
void update(int o, int l, int r, int pos, int val) {
    if (l == r) { seg[o] = val; return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) update(o << 1, l, mid, pos, val);
    else update(o << 1 | 1, mid + 1, r, pos, val);
    seg[o] = igcd(seg[o << 1], seg[o << 1 | 1]);
}

// ---------- 找 p：最大的 i∈[1,n-1] 使 A(i) > C(i)，无则 0 ----------
static int limitP;
int findP(int o, int l, int r, int dl, int dr) {
    if (l > limitP) return 0;
    if (l == r) {
        int a = igcd(seg[o], dl);   // A(l)
        return (a > dr) ? l : 0;    // C(l) = dr
    }
    int mid = (l + r) >> 1;
    int x = igcd(seg[o << 1], dl);        // A(mid)
    int y = igcd(seg[o << 1 | 1], dr);    // C(mid)
    if (x > y) {
        int res = findP(o << 1 | 1, mid + 1, r, x, dr);
        return res ? res : mid;
    }
    return findP(o << 1, l, mid, dl, y);
}

// ---------- 后缀 gcd 和：sum_{i=L-1..R-1} gcd(B_{i+1..R}, dr) ----------
ll sufFull(int o, int l, int r, int dr) {
    if (l == r) return igcd(B[l], dr);
    int mid = (l + r) >> 1;
    int dright = igcd(seg[o << 1 | 1], dr);
    ll res = sufFull(o << 1 | 1, mid + 1, r, dr);
    if (igcd(seg[o << 1], dright) == dright) res += (ll)(mid - l + 1) * dright;
    else res += sufFull(o << 1, l, mid, dright);
    return res;
}
// sum_{i in [l-1, r-1] 且 i<=lim} gcd(...)
ll sufLim(int o, int l, int r, int dr, int lim) {
    if (l - 1 > lim) return 0;
    if (r - 1 <= lim) return sufFull(o, l, r, dr);
    int mid = (l + r) >> 1;
    int dright = igcd(seg[o << 1 | 1], dr);
    ll res = sufLim(o << 1 | 1, mid + 1, r, dr, lim);
    if (mid - 1 <= lim) {
        if (igcd(seg[o << 1], dright) == dright) res += (ll)(mid - l + 1) * dright;
        else res += sufFull(o << 1, l, mid, dright);
    } else {
        res += sufLim(o << 1, l, mid, dright, lim);
    }
    return res;
}

// ---------- 前缀 gcd 和：sum_{i=l..r} gcd(B_1..B_i) 给定 dl=gcd(B_1..B_{l-1}) ----------
ll preFull(int o, int l, int r, int dl) {
    if (l == r) return igcd(dl, B[l]);
    int mid = (l + r) >> 1;
    int dleft = igcd(seg[o << 1], dl);
    ll res = preFull(o << 1, l, mid, dl);
    if (igcd(seg[o << 1 | 1], dleft) == dleft) res += (ll)(r - mid) * dleft;
    else res += preFull(o << 1 | 1, mid + 1, r, dleft);
    return res;
}
// sum_{i in [l,r] 且 i>=st}
ll preLim(int o, int l, int r, int dl, int st) {
    if (r < st) return 0;
    if (l >= st) return preFull(o, l, r, dl);
    int mid = (l + r) >> 1;
    int dleft = igcd(seg[o << 1], dl);
    ll res = preLim(o << 1, l, mid, dl, st);
    if (mid + 1 >= st) {
        if (igcd(seg[o << 1 | 1], dleft) == dleft) res += (ll)(r - mid) * dleft;
        else res += preFull(o << 1 | 1, mid + 1, r, dleft);
    } else {
        res += preLim(o << 1 | 1, mid + 1, r, dleft, st);
    }
    return res;
}

// ---------------- 快速输入 ----------------
static char inBuf[1 << 20];
static int inLen = 0, inPos = 0;
inline int gc() {
    if (inPos >= inLen) { inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin); inPos = 0; if (inLen <= 0) return -1; }
    return inBuf[inPos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    n = readInt(); q = readInt();
    for (int i = 1; i <= n; i++) B[i] = readInt();
    build(1, 1, n);
    limitP = n - 1;
    string out;
    out.reserve((size_t)q * 16);
    char tmp[24];
    for (int t = 0; t < q; t++) {
        int p = readInt(), w = readInt();
        update(1, 1, n, p, w);
        B[p] = w;
        ll g = seg[1];
        ll ans = g;
        if (n >= 2) {
            int pp = findP(1, 1, n, 0, 0);
            ll s1 = 0, s2 = 0;
            // 注意：sufLim 的项含 i=0（C(0)=gcd(B_1..B_n)=g），preLim 的项含 i=n（A(n)=g）
            if (pp >= 1) s1 = sufLim(1, 1, n, 0, pp) - g;
            if (pp + 1 <= n - 1) s2 = preLim(1, 1, n, 0, pp + 1) - g;
            ans += s1 + s2;
        }
        int len = 0;
        if (ans == 0) tmp[len++] = '0';
        while (ans > 0) { tmp[len++] = (char)('0' + ans % 10); ans /= 10; }
        while (len > 0) out.push_back(tmp[--len]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
