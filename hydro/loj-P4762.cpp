#include <bits/stdc++.h>
using namespace std;

/*
  P4762 [CERC2014] Virus synthesis

  Reverse the operations: delete a character from either end (1 op), or,
  for an even palindrome, replace it by its half (1 op).

  For every palindrome (palindromic tree node u) let dp[u] be the minimum
  number of operations needed to build the palindrome u.  Then the answer is
      min over palindromes u occurring in S of  dp[u] + |S| - |u|,
  because after building u by its optimum we simply append/prepend the
  remaining characters of S.

  Transitions for node now = palindrome of cur extended by c on both sides:
    - len[now] odd:
          dp[now] = dp[fail[now]] + len[now] - len[fail[now]]
      (the longest proper palindromic suffix is the only useful seed;
       extending it by single character additions is optimal).
    - len[now] even, len[now] <= 2: dp[now] = len[now].
    - len[now] even, len[now] > 2:
          dp[now] = min(dp[cur] + 1,
                        dp[half[now]] + len[now] / 2 - len[half[now]] + 1)
      where half[now] is the longest palindromic suffix of now whose length
      is at most len[now] / 2.

  All arrays have linear size; every step is amortized O(1), so each test
  case is O(|S|) time and memory.
*/

static const int MAXN = 100005;

static int palLen[MAXN], palFail[MAXN], palHalf[MAXN], palNext[MAXN][4];
static int palDp[MAXN];
static int str_[MAXN];

// Fast buffered input of non-whitespace words.
static char inbuf[1 << 20];
static int inpos = 0, inlen = 0;

static inline int nextCharRaw() {
  if (inpos >= inlen) {
    inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
    inpos = 0;
    if (inlen <= 0) return EOF;
  }
  return (unsigned char)inbuf[inpos++];
}

static int readInt() {
  int c = nextCharRaw();
  while (c != EOF && c <= ' ') c = nextCharRaw();
  if (c == EOF) return -1;
  int x = 0;
  while (c > ' ') {
    x = x * 10 + (c - '0');
    c = nextCharRaw();
  }
  return x;
}

// Reads one non-empty uppercase word into w[1..], returns length.
static int readWord(int *w) {
  int c = nextCharRaw();
  while (c != EOF && c <= ' ') c = nextCharRaw();
  if (c == EOF) return 0;
  int n = 0;
  while (c > ' ') {
    int v;
    if (c == 'A') v = 0;
    else if (c == 'G') v = 1;
    else if (c == 'T') v = 2;
    else v = 3; // C
    w[++n] = v;
    c = nextCharRaw();
  }
  return n;
}

static char outbuf[1 << 20];
static int outpos = 0;
static void writeInt(int x) {
  if (outpos + 16 >= (int)sizeof(outbuf)) {
    fwrite(outbuf, 1, outpos, stdout);
    outpos = 0;
  }
  char tmp[16];
  int t = 0;
  if (x == 0) tmp[t++] = '0';
  while (x > 0) { tmp[t++] = char('0' + x % 10); x /= 10; }
  while (t > 0) outbuf[outpos++] = tmp[--t];
  outbuf[outpos++] = '\n';
}

int main() {
  int T = readInt();
  if (T < 0) return 0;
  while (T--) {
    int n = readWord(str_);
    if (n == 0) { writeInt(0); continue; }

    // node 0: empty palindrome (length 0), node 1: root of length -1
    int tot = 2;
    palLen[0] = 0;
    palLen[1] = -1;
    palFail[0] = 1;
    palFail[1] = 0;
    palHalf[0] = palHalf[1] = 1;
    palDp[0] = palDp[1] = 0;
    palNext[0][0] = palNext[0][1] = palNext[0][2] = palNext[0][3] = 0;
    palNext[1][0] = palNext[1][1] = palNext[1][2] = palNext[1][3] = 0;
    str_[0] = -1;
    int last = 0;
    int ans = n;

    for (int i = 1; i <= n; i++) {
      int c = str_[i];

      int cur = last;
      while (str_[i - palLen[cur] - 1] != c) cur = palFail[cur];

      if (!palNext[cur][c]) {
        int now = tot++;
        palLen[now] = palLen[cur] + 2;
        palNext[now][0] = palNext[now][1] = palNext[now][2] = palNext[now][3] = 0;

        if (palLen[now] == 1) {
          palFail[now] = 0;
          palHalf[now] = 0;
          palDp[now] = 1;
        } else {
          int q = palFail[cur];
          while (str_[i - palLen[q] - 1] != c) q = palFail[q];
          palFail[now] = palNext[q][c];

          int pos = palHalf[cur];
          int limit = palLen[now] >> 1;
          while (str_[i - palLen[pos] - 1] != c || palLen[pos] + 2 > limit)
            pos = palFail[pos];
          palHalf[now] = palNext[pos][c];

          if (palLen[now] & 1) {
            int f = palFail[now];
            palDp[now] = palDp[f] + palLen[now] - palLen[f];
          } else if (palLen[now] == 2) {
            palDp[now] = 2;
          } else {
            int h = palHalf[now];
            int v1 = palDp[cur] + 1;
            int v2 = palDp[h] + (palLen[now] >> 1) - palLen[h] + 1;
            palDp[now] = v1 < v2 ? v1 : v2;
          }
        }
        palNext[cur][c] = now;
      }
      last = palNext[cur][c];
      int val = palDp[last] + n - palLen[last];
      if (val < ans) ans = val;
    }
    writeInt(ans);
  }
  if (outpos) fwrite(outbuf, 1, outpos, stdout);
  return 0;
}
