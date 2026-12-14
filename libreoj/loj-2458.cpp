#include <bits/stdc++.h>
using namespace std;

// Big integer stored as base-2^64 limbs, least-significant limb first.
struct BigInt {
  vector<uint64_t> w;
  BigInt() {}
  BigInt(int n) : w(n, 0) {}
  void trim() {
    while (!w.empty() && w.back() == 0) w.pop_back();
    if (w.empty()) w.push_back(0);
  }
  int bits() const {
    if (w.empty()) return 0;
    int hi = (int)w.size() * 64;
    for (int i = (int)w.size() - 1; i >= 0; --i) {
      if (w[i]) { hi = i * 64 + 64 - __builtin_clzll(w[i]); break; }
    }
    return hi;
  }
};

BigInt add(const BigInt& a, const BigInt& b) {
  BigInt r;
  int n = max((int)a.w.size(), (int)b.w.size());
  r.w.resize(n + 1, 0);
  uint64_t carry = 0;
  for (int i = 0; i < n; ++i) {
    uint64_t av = i < (int)a.w.size() ? a.w[i] : 0;
    uint64_t bv = i < (int)b.w.size() ? b.w[i] : 0;
    uint64_t s = av + bv + carry;
    carry = (s < av) ? 1 : 0;
    r.w[i] = s;
  }
  r.w[n] = carry;
  r.trim();
  return r;
}

// assumes a >= b
BigInt sub(const BigInt& a, const BigInt& b) {
  BigInt r;
  int n = (int)a.w.size();
  r.w.resize(n, 0);
  uint64_t borrow = 0;
  for (int i = 0; i < n; ++i) {
    uint64_t av = a.w[i];
    uint64_t bv = i < (int)b.w.size() ? b.w[i] : 0;
    uint64_t d = av - bv - borrow;
    borrow = (av < bv) || (av == bv && borrow) ? 1 : 0;
    r.w[i] = d;
  }
  r.trim();
  return r;
}

BigInt sub_small(const BigInt& a, uint64_t c) {
  BigInt r = a;
  uint64_t borrow = c;
  for (int i = 0; i < (int)r.w.size() && borrow; ++i) {
    uint64_t d = r.w[i] - borrow;
    borrow = (r.w[i] < borrow) ? 1 : 0;
    r.w[i] = d;
  }
  r.trim();
  return r;
}

BigInt shr1(const BigInt& a) {
  BigInt r = a;
  for (int i = (int)r.w.size() - 1; i >= 0; --i) {
    uint64_t cur = r.w[i];
    uint64_t in = (i + 1 < (int)r.w.size()) ? (r.w[i + 1] & 1ULL) : 0;
    r.w[i] = (cur >> 1) | (in << 63);
  }
  r.trim();
  return r;
}

BigInt shl1(const BigInt& a) {
  BigInt r;
  r.w.resize(a.w.size() + 1, 0);
  for (int i = (int)a.w.size() - 1; i >= 0; --i) {
    uint64_t in = i ? (a.w[i - 1] >> 63) : 0;
    r.w[i] = (a.w[i] << 1) | in;
  }
  r.trim();
  return r;
}

BigInt power2(int p) {
  BigInt r((p >> 6) + 1);
  r.w[p >> 6] |= 1ULL << (p & 63);
  return r;
}

int main() {
  int k;
  if (scanf("%d", &k) != 1) return 0;
  vector<uint64_t> run(k);
  uint64_t L = 0;
  for (int i = 0; i < k; ++i) {
    long long x;
    scanf("%lld", &x);
    run[i] = (uint64_t)x;
    L += run[i];
  }

  if (L == 1) {
    // n = 1, sks(1) = 1 = "1"
    printf("1\n1\n");
    return 0;
  }

  int words = (int)((L + 63) / 64);
  BigInt n(words);
  uint64_t popc = 0;
  uint64_t zero_pairs = 0;

  int bitval = 1;
  uint64_t idx = 0;
  for (int i = 0; i < k; ++i) {
    uint64_t len = run[i];
    uint64_t p_hi = L - 1 - idx;
    uint64_t p_lo = p_hi - len + 1;
    if (bitval == 1) popc += len;
    else if (len >= 1) zero_pairs += len - 1;

    for (uint64_t w = p_lo >> 6; w <= (p_hi >> 6); ++w) {
      uint64_t a = max(p_lo, w << 6);
      uint64_t b = min(p_hi, (w << 6) + 63);
      int la = (int)(a - (w << 6));
      int lb = (int)(b - (w << 6));
      uint64_t mask = ((~0ULL) >> (63 - (lb - la))) << la;
      if (bitval == 1) n.w[w] |= mask;
      else n.w[w] &= ~mask;
    }
    idx += len;
    bitval ^= 1;
  }

  // second bit of n (position L-2, 0-indexed from LSB)
  int b1 = (n.w[(L - 2) >> 6] >> ((L - 2) & 63)) & 1;

  BigInt half = shr1(n);
  BigInt ans;

  if (b1 == 1) {
    // sks = n + 2^(L-1) - popcount - floor(n/2) - C
    ans = add(n, power2((int)L - 1));
    ans = sub_small(ans, popc);
    ans = sub(ans, half);
    ans = sub_small(ans, zero_pairs);
  } else {
    // sks = 2n - 2^(L-2) + 1 - popcount - floor(n/2) - C
    ans = shl1(n);
    ans = sub(ans, power2((int)L - 2));
    ans = add(ans, power2(0));
    ans = sub_small(ans, popc);
    ans = sub(ans, half);
    ans = sub_small(ans, zero_pairs);
  }

  // convert ans to REP
  int hb = ans.bits();
  vector<uint64_t> rep;
  int cur = -1;
  uint64_t cnt = 0;
  for (int p = hb - 1; p >= 0; --p) {
    int b = (ans.w[p >> 6] >> (p & 63)) & 1;
    if (b != cur) {
      if (cnt) rep.push_back(cnt);
      cur = b;
      cnt = 1;
    } else {
      ++cnt;
    }
  }
  if (cnt) rep.push_back(cnt);

  printf("%d\n", (int)rep.size());
  for (size_t i = 0; i < rep.size(); ++i) {
    printf("%llu%c", (unsigned long long)rep[i], i + 1 == rep.size() ? '\n' : ' ');
  }
  return 0;
}
