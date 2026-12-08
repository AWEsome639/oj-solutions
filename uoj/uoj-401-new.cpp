// UOJ #401 【CTSC2018】青蕈领主
// 形态：附件仅 ex_green1/2/3.in/.ans；无 input-quiz、无 type="file"、标题不含 #Challenge
//       ⇒ 标准 IO，必须带 main。
// 做法：记 l_i = i-L_i+1（右端 i 的最长"连续"区间左端）。
//   (1) 必 L_n = n；l 族构成分层区间族，父 = 右侧最近 j>i 且 l_j <= l_i。
//   (2) 每个非叶结点 i 的儿子区间必须恰好铺满 [l_i, i-1]（首儿子左端=l_i、
//       相邻 c+1=l[next]、末儿子右端=i-1），末位 i 为"尾块"。
//   (3) 结点内部方案数只依赖段数 k=儿子数+1，t[k] 由暴力枚举 L=(1..1,n) 定出
//       1,2,2,4,16,88,600,4800,43680,443296,4949920 ...
//   (4) t 的生成函数闭式：y=G(x)=sum n! x^n, u(y)=sum t[k+1] y^k，满足一阶方程
//       y u'(u-y-1)=u(u-2y-1)  ⇒  t[k]=c_{k-1}，c_0=1,c_1=2,
//       c_n = sum_{i=1}^{n-1} (n-i-1) c_i c_{n-i} + (3-n) c_{n-1}   (n>=2)。
//       该式用 CDQ 分治 + NTT 做到 O(n log^2 n) 预处理。
//   (5) 答案 = prod 非叶结点 t[儿子数+1] mod 998244353；任一检查失败 ⇒ 0。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
typedef long long ll;
static const ll MOD = 998244353;

// ---------------- NTT ----------------
static ll pw(ll b, ll e) { ll r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
static void ntt(std::vector<ll>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll w = inv ? pw(3, (MOD - 1) - (MOD - 1) / len) : pw(3, (MOD - 1) / len);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < len / 2; j++) {
                ll u = a[i + j], v = a[i + j + len / 2] * wn % MOD;
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                wn = wn * w % MOD;
            }
        }
    }
    if (inv) { ll ni = pw(n, MOD - 2); for (int i = 0; i < n; i++) a[i] = a[i] * ni % MOD; }
}

// ---------------- t 预处理（CDQ + NTT）----------------
static int LIM = 0;                 // 需要 c[0..LIM]
static std::vector<ll> C, D, ACC;   // C[i]=c_i, D[i]=(i-1)*c_i, ACC[i]=累积和

static void solve(int l, int r) {
    if (l == r) {
        if (l == 1) C[1] = 2;
        else C[l] = (ACC[l] + (ll)(3 - l + MOD) % MOD * C[l - 1]) % MOD;
        C[l] %= MOD;
        D[l] = (ll)(l - 1) * C[l] % MOD;
        return;
    }
    int mid = (l + r) >> 1;
    solve(l, mid);
    // 把 max(i,j) in [l,mid] 的贡献加到 acc[n] (n in [mid+1,r])；权重 (j-1) 落在"第二下标"
    int W = r - l;                      // n<=r 时 j (或 i) 的跨度上限
    {   // Part A: i in [l,mid], j in [1, min(mid,W)]
        int al = mid - l + 1, bl = std::min(mid, W);
        int len = 1; while (len < al + bl) len <<= 1;
        std::vector<ll> A(len, 0), B(len, 0);
        for (int t = 0; t < al; t++) A[t] = C[l + t];
        for (int t = 0; t < bl; t++) B[t] = D[1 + t];
        ntt(A, false); ntt(B, false);
        for (int i = 0; i < len; i++) A[i] = A[i] * B[i] % MOD;
        ntt(A, true);
        for (int n = mid + 1; n <= r; n++) { int idx = n - l - 1; if (idx >= 0 && idx < len) ACC[n] = (ACC[n] + A[idx]) % MOD; }
    }
    if (l > 1) {   // Part B: i in [1, min(l-1,W)], j in [l,mid]
        int al = std::min(l - 1, W), bl = mid - l + 1;
        int len = 1; while (len < al + bl) len <<= 1;
        std::vector<ll> A(len, 0), B(len, 0);
        for (int t = 0; t < al; t++) A[t] = C[1 + t];
        for (int t = 0; t < bl; t++) B[t] = D[l + t];
        ntt(A, false); ntt(B, false);
        for (int i = 0; i < len; i++) A[i] = A[i] * B[i] % MOD;
        ntt(A, true);
        for (int n = mid + 1; n <= r; n++) { int idx = n - l - 1; if (idx >= 0 && idx < len) ACC[n] = (ACC[n] + A[idx]) % MOD; }
    }
    solve(mid + 1, r);
}
static void buildT(int maxk) {          // 需要 c[0..maxk]
    LIM = maxk + 1;
    C.assign(LIM + 2, 0); D.assign(LIM + 2, 0); ACC.assign(LIM + 2, 0);
    C[0] = 1; C[1] = 2; D[1] = 0; D[0] = 0;
    if (LIM >= 2) solve(2, LIM);
    C[0] = 1; D[0] = 0;
}

int main() {
    int Tn, n;
    if (scanf("%d %d", &Tn, &n) != 2) return 0;
    std::vector<int> L(n + 1), l(n + 1), par(n + 1), cnt(n + 1), head(n + 1), nxt(n + 1);
    buildT(n + 1);
    std::vector<int> st; st.reserve(n + 2);
    std::vector<std::vector<int>> ch(n + 1);
    for (int tc = 0; tc < Tn; tc++) {
        for (int i = 1; i <= n; i++) if (scanf("%d", &L[i]) != 1) return 0;
        bool ok = true;
        if (n >= 1 && L[n] != n) ok = false;
        for (int i = 1; i <= n && ok; i++) {
            if (L[i] < 1 || L[i] > i) { ok = false; break; }
            l[i] = i - L[i] + 1;
        }
        if (!ok) { puts("0"); continue; }
        st.clear();
        for (int i = n; i >= 1; i--) {
            while (!st.empty() && l[st.back()] > l[i]) st.pop_back();
            par[i] = st.empty() ? 0 : st.back();
            st.push_back(i);
        }
        for (int i = 1; i <= n; i++) { ch[i].clear(); cnt[i] = 0; }
        for (int i = 1; i < n; i++) {
            if (par[i] == 0) { ok = false; break; }
            ch[par[i]].push_back(i); cnt[par[i]]++;
        }
        if (!ok) { puts("0"); continue; }
        ll ans = 1;
        for (int i = 1; i <= n && ok; i++) {
            if (L[i] == 1) { if (cnt[i]) ok = false; continue; }
            int c = cnt[i];
            if (c == 0) { ok = false; break; }
            // 儿子必须恰好铺满 [l_i, i-1]
            if (l[ch[i][0]] != l[i]) { ok = false; break; }
            for (int k = 1; k < c; k++) if (ch[i][k - 1] + 1 != l[ch[i][k]]) { ok = false; break; }
            if (!ok) break;
            if (ch[i][c - 1] != i - 1) { ok = false; break; }
            int kk = c + 1;                       // 段数
            if (kk > LIM) { ok = false; break; }
            ans = ans * C[kk - 1] % MOD;
        }
        printf("%lld\n", ok ? ans : 0LL);
    }
    return 0;
}
