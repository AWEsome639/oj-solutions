#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXNODE = 2500000;
struct Node { int l, r, sz; unsigned int pri; unsigned char rev; char c; };
static Node* t;
static int tot = 1;
static unsigned int sd = 2463534242u;
static inline unsigned int rnd() { sd ^= sd << 13; sd ^= sd >> 17; sd ^= sd << 5; return sd; }
static inline int sz(int x) { return x ? t[x].sz : 0; }
static inline void upd(int x) { t[x].sz = 1 + sz(t[x].l) + sz(t[x].r); }
static inline int mk(char c) {
  int x = tot++;
  t[x].l = t[x].r = 0; t[x].sz = 1; t[x].pri = rnd(); t[x].rev = 0; t[x].c = c;
  return x;
}
static inline int cl(int x) {
  int y = tot++;
  t[y] = t[x];
  return y;
}
static inline void apprev(int x) {
  if (!x) return;
  t[x].rev ^= 1;
  int y = t[x].l; t[x].l = t[x].r; t[x].r = y;
}
static int pushp(int x) {
  if (!t[x].rev) return x;
  int l = t[x].l, r = t[x].r;
  if (l) { l = cl(l); apprev(l); }
  if (r) { r = cl(r); apprev(r); }
  t[x].l = l; t[x].r = r; t[x].rev = 0;
  return x;
}
static void splitp(int x, int k, int& a, int& b) {
  if (!x) { a = b = 0; return; }
  x = cl(x); x = pushp(x);
  int ls = sz(t[x].l);
  if (ls + 1 <= k) { a = x; splitp(t[x].r, k - ls - 1, t[x].r, b); upd(a); }
  else { b = x; splitp(t[x].l, k, a, t[x].l); upd(b); }
}
static int mergep(int a, int b) {
  if (!a) return b;
  if (!b) return a;
  if (t[a].pri > t[b].pri) { a = cl(a); a = pushp(a); t[a].r = mergep(t[a].r, b); upd(a); return a; }
  b = cl(b); b = pushp(b); t[b].l = mergep(a, t[b].l); upd(b); return b;
}
static char kth(int root, int k) {
  int x = cl(root);
  while (1) {
    x = pushp(x);
    int ls = sz(t[x].l);
    if (k < ls) x = cl(t[x].l);
    else if (k == ls) return t[x].c;
    else { k -= ls + 1; x = cl(t[x].r); }
  }
}

static char ibuf[1 << 22];
static char obuf[1 << 22];
static int opos = 0;

int main() {
  t = (Node*)malloc(sizeof(Node) * (size_t)MAXNODE);
  if (!t) return 1;
  size_t n = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
  ibuf[n] = 0;
  char* p = ibuf;
  while (*p && *p <= ' ') ++p;
  int slen = 0;
  char* st = p;
  while (p[slen] > ' ') ++slen;
  p += slen;
  int root = 0;
  for (int i = 0; i < slen; ++i) root = mergep(root, mk(st[i]));
  int q = 0;
  while (*p && (*p < '0' || *p > '9')) ++p;
  while (*p >= '0' && *p <= '9') { q = q * 10 + (*p - '0'); ++p; }
  int cap = q + 2;
  int* roots = (int*)malloc(sizeof(int) * (size_t)cap);
  int ri = 0;
  roots[ri++] = root;
  for (int i = 0; i < q; ++i) {
    while (*p && (*p < '0' || *p > '9')) ++p;
    int type = 0;
    while (*p >= '0' && *p <= '9') { type = type * 10 + (*p - '0'); ++p; }
    int A = 0, B = 0;
    while (*p && (*p < '0' || *p > '9')) ++p;
    while (*p >= '0' && *p <= '9') { A = A * 10 + (*p - '0'); ++p; }
    if (type == 3) {
      obuf[opos++] = (char)kth(root, A);
      obuf[opos++] = '\n';
    } else if (type == 4) {
      while (*p && (*p < '0' || *p > '9')) ++p;
      while (*p >= '0' && *p <= '9') { B = B * 10 + (*p - '0'); ++p; }
      int ver = A < ri ? A : ri - 1;
      obuf[opos++] = (char)kth(roots[ver], B);
      obuf[opos++] = '\n';
    } else {
      while (*p && (*p < '0' || *p > '9')) ++p;
      while (*p >= '0' && *p <= '9') { B = B * 10 + (*p - '0'); ++p; }
      if (A > B) { int tmp = A; A = B; B = tmp; }
      int a, b, c, mid, tmp;
      splitp(root, A, a, b);
      splitp(b, B - A + 1, mid, c);
      if (type == 1) { tmp = mergep(a, c); root = mergep(mid, tmp); }
      else { tmp = mergep(a, c); root = mergep(tmp, mid); }
    }
    roots[ri++] = root;
  }
  fwrite(obuf, 1, opos, stdout);
  return 0;
}
