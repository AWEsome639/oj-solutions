// ADAPOWER - Ada and Power
// Query type 2: check whether given matrix B equals A^2 of current A.
// Random vector fingerprint: compare A*(A*r) with B*r under two moduli.
#include <cstdio>
#include <vector>
using namespace std;

typedef long long ll;

static const ll P1 = 1000000007LL;
static const ll P2 = 1000000009LL;

static char inbuf[1 << 20];
static int inlen = 0, inpos = 0;

static inline int gc() {
  if (inpos == inlen) {
    inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
    inpos = 0;
    if (inlen == 0) return -1;
  }
  return inbuf[inpos++];
}

static inline ll readll() {
  ll x = 0;
  int c = gc();
  while (c != '-' && (c < '0' || c > '9')) c = gc();
  bool neg = false;
  if (c == '-') { neg = true; c = gc(); }
  while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
  return neg ? -x : x;
}

static void genVec(int n, ll P, unsigned long long seed, vector<ll>& r) {
  r.resize(n);
  unsigned long long s = seed;
  for (int i = 0; i < n; i++) {
    s = (s * 1103515245ULL + 12345ULL) & 0x7FFFFFFFFFFFULL;
    r[i] = (ll)(s % (unsigned long long)P);
  }
}

int main() {
  int N = (int)readll();
  int Q = (int)readll();
  vector<vector<ll> > A(N, vector<ll>(N, 0));
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
      A[i][j] = readll();

  vector<ll> r1, r2;
  genVec(N, P1, 123456789ULL, r1);
  genVec(N, P2, 987654321ULL, r2);

  while (Q--) {
    int t = (int)readll();
    if (t == 1) {
      int x = (int)readll(), y = (int)readll();
      int X = (int)readll(), Y = (int)readll();
      ll V = readll();
      for (int i = x; i <= X; i++)
        for (int j = y; j <= Y; j++)
          A[i][j] += V;
    } else {
      vector<vector<ll> > B(N, vector<ll>(N, 0));
      for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
          B[i][j] = readll();

      bool ok = true;
      for (int m = 0; m < 2 && ok; m++) {
        ll P = (m == 0) ? P1 : P2;
        const vector<ll>& r = (m == 0) ? r1 : r2;
        vector<ll> t(N, 0), u(N, 0), v(N, 0);
        for (int i = 0; i < N; i++) {
          ll s = 0;
          const ll* ai = A[i].data();
          for (int j = 0; j < N; j++)
            s = (s + ai[j] * r[j]) % P;
          t[i] = s;
        }
        for (int i = 0; i < N; i++) {
          ll s = 0;
          const ll* ai = A[i].data();
          for (int j = 0; j < N; j++)
            s = (s + ai[j] * t[j]) % P;
          u[i] = s;
        }
        for (int i = 0; i < N; i++) {
          ll s = 0;
          const ll* bi = B[i].data();
          for (int j = 0; j < N; j++)
            s = (s + (bi[j] % P) * r[j]) % P;
          v[i] = s;
        }
        for (int i = 0; i < N; i++) {
          if (u[i] != v[i]) { ok = false; break; }
        }
      }
      printf(ok ? "yes\n" : "no\n");
    }
  }
  return 0;
}
