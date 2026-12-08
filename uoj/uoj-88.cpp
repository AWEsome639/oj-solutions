// UOJ #88 【集训队互测2015】Robot
// 模型：位置对时间分段线性，答案 = max(max_i p_i(t), max_i -p_i(t))。
// 做法：每段直线挂到「查询下标」线段树 O(log Q) 个节点，DFS + 可回滚 Li Chao 树求区间最值。
// 复杂度 O((n+C) log^2 Q + Q log Q)。
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

typedef long long ll;

namespace uoj88 {

// ---------- 输入 ----------
struct Reader {
  const char *p, *e;
  Reader(const char *d, size_t n) : p(d), e(d + n) {}
  inline bool nextInt(ll &v) {
    while (p < e && (*p < '0' || *p > '9') && *p != '-') ++p;
    if (p >= e) return false;
    bool neg = false;
    if (*p == '-') {
      neg = true;
      ++p;
    }
    ll x = 0;
    while (p < e && *p >= '0' && *p <= '9') {
      x = x * 10 + (*p - '0');
      ++p;
    }
    v = neg ? -x : x;
    return true;
  }
  inline void nextStr(char *dst) {
    while (p < e && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')) ++p;
    while (p < e && *p != ' ' && *p != '\n' && *p != '\r' && *p != '\t') *dst++ = *p++;
    *dst = 0;
  }
};

const int MAXN = 100005;
const int MAXM = 700005;   // m = C + Q，第 4/9 点可达 6e5
const int MAXL = 200005;   // 直线数 = n + C <= 2e5
const int MAXQ = 500005;   // 查询数 <= 5e5

// ---------- 可回滚 Li Chao 树（离散 x 下标 [0,q-1]，维护 sgn*(V[id]*x+B[id]) 的最大值） ----------
struct LiChao {
  int q;
  const ll *X;
  const ll *V;
  const ll *B;
  int sgn;
  int *tr;
  std::vector<int> hn, hv;

  inline ll ev(int id, ll x) const { return sgn * (V[id] * x + B[id]); }

  inline void rollback(size_t mark) {
    while (hn.size() > mark) {
      tr[hn.back()] = hv.back();
      hn.pop_back();
      hv.pop_back();
    }
  }

  void insert(int id) {
    int node = 1, l = 0, r = q - 1;
    for (;;) {
      int mid = (l + r) >> 1;
      int cur = tr[node];
      if (cur < 0) {
        tr[node] = id;
        hn.push_back(node);
        hv.push_back(-1);
        return;
      }
      if (ev(id, X[mid]) > ev(cur, X[mid])) {  // 中点更优 ⇒ 换
        hn.push_back(node);
        hv.push_back(cur);
        tr[node] = id;
        id = cur;
        cur = tr[node];
      }
      if (l == r) return;
      if (ev(id, X[l]) > ev(cur, X[l])) {
        node <<= 1;
        r = mid;
      } else if (ev(id, X[r]) > ev(cur, X[r])) {
        node = (node << 1) | 1;
        l = mid + 1;
      } else {
        return;  // 处处不更优
      }
    }
  }

  ll query(int idx) const {
    ll x = X[idx], best = -(1LL << 62);
    int node = 1, l = 0, r = q - 1;
    for (;;) {
      if (tr[node] >= 0) {
        ll v = ev(tr[node], x);
        if (v > best) best = v;
      }
      if (l == r) break;
      int mid = (l + r) >> 1;
      if (idx <= mid) {
        node <<= 1;
        r = mid;
      } else {
        node = (node << 1) | 1;
        l = mid + 1;
      }
    }
    return best;
  }
};

// ---------- 全局数据 ----------
static ll gA[MAXN];
static ll gT[MAXM];
static int gType[MAXM];  // 0=command, 1=query
static int gK[MAXM];
static ll gX[MAXM];
static ll gQt[MAXQ];      // 查询时刻（非降）
static ll gLV[MAXL], gLB[MAXL];
static int gLo[MAXL], gHi[MAXL];
static int gStartRob[MAXN + 2];
static ll gCT[MAXL], gCX[MAXL];  // 按机器人分组的命令

// ---------- 主过程 ----------
static void solveBuffer(const char *data, size_t len, std::string &out) {
  out.clear();
  Reader rd(data, len);
  ll n64, m64;
  if (!rd.nextInt(n64)) return;
  if (!rd.nextInt(m64)) return;
  if (n64 <= 0 || m64 < 0) return;
  int n = (int)n64, m = (int)m64;
  assert(n <= MAXN && m <= MAXM);
  for (int i = 1; i <= n; ++i) {
    ll v;
    rd.nextInt(v);
    gA[i] = v;
  }
  int Q = 0;
  for (int i = 0; i < m; ++i) {
    ll t, k = 0, x = 0;
    rd.nextInt(t);
    char s[16];
    rd.nextStr(s);
    int tp;
    if (s[0] == 'c') {  // command
      tp = 0;
      rd.nextInt(k);
      rd.nextInt(x);
    } else {  // query
      tp = 1;
      gQt[Q++] = t;
    }
    gT[i] = t;
    gType[i] = tp;
    gK[i] = (int)k;
    gX[i] = x;
  }
  if (Q == 0) return;
  assert(Q <= MAXQ);

  // 命令按机器人分组（计数排序，保持时间顺序）
  static int cntRob[MAXN + 2];
  for (int i = 1; i <= n + 2; ++i) cntRob[i] = 0;
  for (int i = 0; i < m; ++i)
    if (gType[i] == 0) ++cntRob[gK[i]];
  gStartRob[1] = 0;
  for (int i = 1; i <= n; ++i) gStartRob[i + 1] = gStartRob[i] + cntRob[i];
  {
    static int curPos[MAXN + 2];
    for (int i = 1; i <= n + 1; ++i) curPos[i] = gStartRob[i];
    for (int i = 0; i < m; ++i)
      if (gType[i] == 0) {
        gCT[curPos[gK[i]]] = gT[i];
        gCX[curPos[gK[i]]] = gX[i];
        ++curPos[gK[i]];
      }
  }

  // 拆段：[curT, nextT) 上 p = curV*t + (curPos - curV*curT)
  int LC = 0;
  for (int k = 1; k <= n; ++k) {
    ll curT = 0, curPos = gA[k], curV = 0;
    for (int j = gStartRob[k]; j < gStartRob[k + 1]; ++j) {
      ll t = gCT[j], x = gCX[j];
      int lo = (int)(std::lower_bound(gQt, gQt + Q, curT) - gQt);
      int hi = (int)(std::lower_bound(gQt, gQt + Q, t) - gQt) - 1;
      if (lo <= hi) {
        assert(LC < MAXL);
        gLV[LC] = curV;
        gLB[LC] = curPos - curV * curT;
        gLo[LC] = lo;
        gHi[LC] = hi;
        ++LC;
      }
      curPos += curV * (t - curT);
      curV = x;
      curT = t;
    }
    int lo = (int)(std::lower_bound(gQt, gQt + Q, curT) - gQt);
    int hi = Q - 1;
    if (lo <= hi) {
      gLV[LC] = curV;
      gLB[LC] = curPos - curV * curT;
      gLo[LC] = lo;
      gHi[LC] = hi;
      ++LC;
    }
  }

  int base = 1;
  while (base < Q) base <<= 1;
  int nodes = base << 1;
  std::vector<int> cnt(nodes + 2, 0);
  for (int i = 0; i < LC; ++i) {
    int L = gLo[i] + base, R = gHi[i] + base + 1;
    while (L < R) {
      if (L & 1) ++cnt[L++];
      if (R & 1) ++cnt[--R];
      L >>= 1;
      R >>= 1;
    }
  }
  std::vector<int> start(nodes + 2, 0);
  for (int i = 1; i <= nodes; ++i) start[i + 1] = start[i] + cnt[i];
  std::vector<int> items((size_t)start[nodes + 1]);
  {
    std::vector<int> cur(start.begin(), start.end());
    for (int i = 0; i < LC; ++i) {
      int L = gLo[i] + base, R = gHi[i] + base + 1;
      while (L < R) {
        if (L & 1) items[cur[L]++] = i, ++L;
        if (R & 1) --R, items[cur[R]++] = i;
        L >>= 1;
        R >>= 1;
      }
    }
  }

  std::vector<ll> res(Q, 0);
  std::vector<ll> cur(Q, 0);
  std::vector<int> tr(4 * (size_t)Q + 4);

  LiChao lc;
  lc.q = Q;
  lc.X = gQt;
  lc.V = gLV;
  lc.B = gLB;
  lc.tr = tr.data();
  lc.hn.reserve(1 << 16);
  lc.hv.reserve(1 << 16);

  struct Frame {
    int node, l, r, state;
    size_t mark;
  };
  std::vector<Frame> st;
  st.reserve(64);

  for (int pass = 0; pass < 2; ++pass) {
    lc.sgn = (pass == 0) ? 1 : -1;
    std::fill(tr.begin(), tr.end(), -1);
    lc.hn.clear();
    lc.hv.clear();
    st.clear();
    st.push_back(Frame{1, 0, base - 1, 0, 0});
    while (!st.empty()) {
      Frame &f = st.back();
      if (f.state == 0) {
        if (f.l >= Q) {
          st.pop_back();
          continue;
        }
        f.mark = lc.hn.size();
        for (int i = start[f.node]; i < start[f.node + 1]; ++i) lc.insert(items[i]);
        if (f.l == f.r) {
          cur[f.l] = lc.query(f.l);
          lc.rollback(f.mark);
          st.pop_back();
          continue;
        }
        f.state = 1;
        int mid = (f.l + f.r) >> 1;
        st.push_back(Frame{f.node << 1, f.l, mid, 0, 0});
        continue;
      }
      if (f.state == 1) {
        int mid = (f.l + f.r) >> 1;
        f.state = 2;
        st.push_back(Frame{(f.node << 1) | 1, mid + 1, f.r, 0, 0});
        continue;
      }
      lc.rollback(f.mark);
      st.pop_back();
    }
    for (int i = 0; i < Q; ++i) {
      if (pass == 0)
        res[i] = cur[i];
      else if (cur[i] > res[i])
        res[i] = cur[i];
    }
  }

  // 输出
  char buf[32];
  for (int i = 0; i < Q; ++i) {
    int ln = 0;
    ll v = res[i];
    if (v == 0) {
      buf[ln++] = '0';
    } else {
      char tmp[24];
      int tl = 0;
      bool neg = v < 0;
      unsigned long long uv = neg ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
      while (uv) {
        tmp[tl++] = (char)('0' + (int)(uv % 10));
        uv /= 10;
      }
      if (neg) buf[ln++] = '-';
      while (tl) buf[ln++] = tmp[--tl];
    }
    buf[ln++] = '\n';
    out.append(buf, ln);
  }
}

}  // namespace uoj88

#ifndef UOJ88_NO_MAIN
int main() {
  std::vector<char> buf;
  buf.resize(1 << 20);
  size_t len = 0, cap = buf.size();
  for (;;) {
    if (len == cap) {
      cap <<= 1;
      buf.resize(cap);
    }
    size_t got = fread(buf.data() + len, 1, cap - len, stdin);
    len += got;
    if (got == 0) break;
  }
  std::string out;
  uoj88::solveBuffer(buf.data(), len, out);
  if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
  return 0;
}
#endif
