#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXV = 700005;
static int ch0[MAXV], ch1[MAXV], fa[MAXV], valv[MAXV], mxv[MAXV], eu[MAXV], ev[MAXV];
static unsigned char rv[MAXV];

static inline bool isroot(int x) {
  int f = fa[x];
  return f == 0 || (ch0[f] != x && ch1[f] != x);
}
static inline void pushup(int x) {
  int best = x;
  int l = ch0[x];
  if (l && valv[mxv[l]] > valv[best]) best = mxv[l];
  int r = ch1[x];
  if (r && valv[mxv[r]] > valv[best]) best = mxv[r];
  mxv[x] = best;
}
static inline void pushrev(int x) {
  if (!x) return;
  int t = ch0[x];
  ch0[x] = ch1[x];
  ch1[x] = t;
  rv[x] ^= 1;
}
static inline void pushdown(int x) {
  if (rv[x]) {
    pushrev(ch0[x]);
    pushrev(ch1[x]);
    rv[x] = 0;
  }
}
static void rotateNode(int x) {
  int p = fa[x], g = fa[p];
  int right = (ch1[p] == x);
  int b = right ? ch0[x] : ch1[x];
  if (!isroot(p)) {
    if (ch0[g] == p) ch0[g] = x;
    else ch1[g] = x;
  }
  fa[x] = g;
  if (right) {
    ch1[p] = b;
    if (b) fa[b] = p;
    ch0[x] = p;
  } else {
    ch0[p] = b;
    if (b) fa[b] = p;
    ch1[x] = p;
  }
  fa[p] = x;
  pushup(p);
  pushup(x);
}
static int stk[MAXV];
static void splay(int x) {
  int top = 0, y = x;
  stk[top++] = y;
  while (!isroot(y)) {
    y = fa[y];
    stk[top++] = y;
  }
  while (top) pushdown(stk[--top]);
  while (!isroot(x)) {
    int p = fa[x], g = fa[p];
    if (!isroot(p)) {
      if ((ch0[p] == x) == (ch0[g] == p)) rotateNode(p);
      else rotateNode(x);
    }
    rotateNode(x);
  }
}
static void access(int x) {
  int last = 0, y = x;
  while (y) {
    splay(y);
    ch1[y] = last;
    pushup(y);
    last = y;
    y = fa[y];
  }
  splay(x);
}
static void makeroot(int x) {
  access(x);
  pushrev(x);
}
static int findroot(int x) {
  access(x);
  int y = x;
  while (1) {
    pushdown(y);
    if (ch0[y]) y = ch0[y];
    else break;
  }
  splay(y);
  return y;
}
static void linkNode(int x, int y) {
  makeroot(x);
  fa[x] = y;
}
static void cutNode(int x, int y) {
  makeroot(x);
  access(y);
  ch0[y] = 0;
  fa[x] = 0;
  pushup(y);
}

static char ibuf[1 << 24];
static char obuf[1 << 24];
static int opos = 0;
static void wrLL(long long v) {
  char tmp[24];
  int k = 0;
  if (v == 0) tmp[k++] = '0';
  while (v > 0) {
    tmp[k++] = (char)('0' + (int)(v % 10));
    v /= 10;
  }
  while (k > 0) obuf[opos++] = tmp[--k];
  obuf[opos++] = '\n';
}

static char* rp;
static long long rd() {
  while (*rp && (*rp < '0' || *rp > '9') && *rp != '-') ++rp;
  int neg = 0;
  if (*rp == '-') { neg = 1; ++rp; }
  long long v = 0;
  while (*rp >= '0' && *rp <= '9') { v = v * 10 + (*rp - '0'); ++rp; }
  return neg ? -v : v;
}

int main() {
  size_t n = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
  ibuf[n] = 0;
  rp = ibuf;
  int N = (int)rd();
  int M = (int)rd();
  for (int i = 1; i <= N; ++i) { valv[i] = -1; mxv[i] = i; }
  int nextNode = N + 1;
  long long ans = 0, l = 0;
  for (int q = 0; q < M; ++q) {
    long long a = rd(), b = rd(), c = rd();
    a ^= l; b ^= l; c ^= l;
    int u = (int)a + 1, v = (int)b + 1;
    int w = (int)c;
    if (u != v) {
      makeroot(u);
      if (findroot(v) != u) {
        int e = nextNode++;
        valv[e] = w; mxv[e] = e; ch0[e] = ch1[e] = fa[e] = 0; rv[e] = 0;
        eu[e] = u; ev[e] = v;
        linkNode(u, e);
        linkNode(e, v);
        ans += w;
      } else {
        makeroot(u);
        access(v);
        int m = mxv[v];
        if (w < valv[m]) {
          int p1 = eu[m], p2 = ev[m];
          int old = valv[m];
          cutNode(m, p1);
          cutNode(m, p2);
          valv[m] = w; ch0[m] = ch1[m] = fa[m] = 0; rv[m] = 0; mxv[m] = m;
          eu[m] = u; ev[m] = v;
          linkNode(u, m);
          linkNode(m, v);
          ans += (long long)w - old;
        }
      }
    }
    l = ans;
    wrLL(ans);
  }
  fwrite(obuf, 1, opos, stdout);
  return 0;
}
