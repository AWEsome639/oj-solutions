#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll dp[21][16];

static char ibuf[1 << 20];
static int ip = 0, ilen = 0;
static inline int gc() {
  if (ip == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ip = 0; if (ilen == 0) return -1; }
  return ibuf[ip++];
}
static inline ll readll() {
  int c = gc(); while (c != '-' && (c < '0' || c > '9')) c = gc();
  ll x = 0; bool neg = false;
  if (c == '-') { neg = true; c = gc(); }
  while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
  return neg ? -x : x;
}

static char obuf[1 << 20];
static int op = 0;
static inline void flushout() { fwrite(obuf, 1, op, stdout); op = 0; }
static inline void writell(ll x) {
  if (op > (1 << 20) - 24) flushout();
  if (x == 0) { obuf[op++] = '0'; return; }
  char tmp[24]; int t = 0;
  while (x > 0) { tmp[t++] = char('0' + x % 10); x /= 10; }
  while (t--) obuf[op++] = tmp[t];
}
static inline void writech(char c) { obuf[op++] = c; }

// count numbers in [0,N] whose digit xor is 0 (number 0 included)
ll countZero(ll N) {
  if (N < 0) return 0;
  string s = to_string(N);
  int n = s.size();
  ll ans = 0;
  int xr = 0;
  for (int i = 0; i < n; i++) {
    int lim = s[i] - '0';
    int rem = n - i - 1;
    for (int d = 0; d < lim; d++) {
      ans += dp[rem][xr ^ d];
    }
    xr ^= lim;
  }
  if (xr == 0) ans++;
  return ans;
}

int main() {
  dp[0][0] = 1;
  for (int l = 1; l <= 20; l++) {
    for (int v = 0; v < 16; v++) {
      dp[l][v] = 0;
      for (int d = 0; d <= 9; d++) dp[l][v] += dp[l - 1][v ^ d];
    }
  }
  int T = (int)readll();
  while (T--) {
    ll A = readll(), B = readll();
    ll zeroB = countZero(B) - 1;    // 1..B, xor=0
    ll zeroA = countZero(A - 1) - 1;
    ll bob = zeroB - zeroA;
    ll alice = (B - A + 1) - bob;
    writell(alice); writech(' '); writell(bob); writech('\n');
  }
  flushout();
  return 0;
}
