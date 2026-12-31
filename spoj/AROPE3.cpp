#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 200005;
struct Node { int l, r, sz; unsigned int pri; unsigned char rev; char c; };
static Node t[MAXN];
static int tot = 1;
static unsigned int sd = 88172645u;
static inline unsigned int rnd() { sd ^= sd << 13; sd ^= sd >> 17; sd ^= sd << 5; return sd; }
static inline int sz(int x) { return x ? t[x].sz : 0; }
static inline void upd(int x) { t[x].sz = 1 + sz(t[x].l) + sz(t[x].r); }
static inline int mk(char c) {
  t[tot].l = t[tot].r = 0; t[tot].sz = 1; t[tot].pri = rnd();
  t[tot].rev = 0; t[tot].c = c; return tot++;
}
static inline void apprev(int x) {
  if (!x) return;
  t[x].rev ^= 1;
  int y = t[x].l; t[x].l = t[x].r; t[x].r = y;
}
static inline void push(int x) {
  if (t[x].rev) { apprev(t[x].l); apprev(t[x].r); t[x].rev = 0; }
}
static void split(int x, int k, int& a, int& b) {
  if (!x) { a = b = 0; return; }
  push(x);
  if (sz(t[x].l) + 1 <= k) { a = x; split(t[x].r, k - sz(t[x].l) - 1, t[x].r, b); upd(a); }
  else { b = x; split(t[x].l, k, a, t[x].l); upd(b); }
}
static int merge(int a, int b) {
  if (!a) return b;
  if (!b) return a;
  if (t[a].pri > t[b].pri) { push(a); t[a].r = merge(t[a].r, b); upd(a); return a; }
  push(b); t[b].l = merge(a, t[b].l); upd(b); return b;
}
static int kth(int x, int k) {
  while (1) {
    push(x);
    int ls = sz(t[x].l);
    if (k < ls) x = t[x].l;
    else if (k == ls) return t[x].c;
    else { k -= ls + 1; x = t[x].r; }
  }
}

static char ibuf[1 << 22];
static char obuf[1 << 22];
static int opos = 0;

int main() {
  size_t n = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
  ibuf[n] = 0;
  char* p = ibuf;
  while (*p && *p <= ' ') ++p;
  int slen = 0;
  char* st = p;
  while (p[slen] > ' ') ++slen;
  p += slen;
  int root = 0;
  for (int i = 0; i < slen; ++i) root = merge(root, mk(st[i]));
  long long q = 0;
  while (*p && (*p < '0' || *p > '9')) ++p;
  while (*p >= '0' && *p <= '9') { q = q * 10 + (*p - '0'); ++p; }
  for (long long i = 0; i < q; ++i) {
    while (*p && (*p < '0' || *p > '9')) ++p;
    int type = 0;
    while (*p >= '0' && *p <= '9') { type = type * 10 + (*p - '0'); ++p; }
    int A = 0, B = 0;
    while (*p && *p <= ' ') ++p;
    if (type == 3) {
      while (*p && (*p < '0' || *p > '9')) ++p;
      while (*p >= '0' && *p <= '9') { A = A * 10 + (*p - '0'); ++p; }
      obuf[opos++] = (char)kth(root, A);
      obuf[opos++] = '\n';
      continue;
    }
    while (*p && (*p < '0' || *p > '9')) ++p;
    while (*p >= '0' && *p <= '9') { A = A * 10 + (*p - '0'); ++p; }
    while (*p && (*p < '0' || *p > '9')) ++p;
    while (*p >= '0' && *p <= '9') { B = B * 10 + (*p - '0'); ++p; }
    if (A > B) { int tmp = A; A = B; B = tmp; }
    int a, b, c, mid, tmp;
    split(root, A, a, b);
    split(b, B - A + 1, mid, c);
    apprev(mid);
    if (type == 1) { tmp = merge(a, c); root = merge(mid, tmp); }
    else { tmp = merge(a, c); root = merge(tmp, mid); }
  }
  fwrite(obuf, 1, opos, stdout);
  return 0;
}
