// UOJ #717 扑克比大小 —— b 稿：只修「后缀恰好终止在内部节点」这一个 bug
//
// 模型：Z 手牌 = a 的某个不同子串（按内容去重）；每轮比顶牌，小者胜、同则塞回牌堆底
//       ==> 等价于比较无限周期序列 Z^∞ 与 A^∞，首个不同处小者胜，全程相同为平（不算赢）
// 判据：Z 赢 A  <=>  Z^∞ < A^∞  <=>  ZA < AZ
//
// 分解（互不相交）：
//   (1) Z 是 D = A^∞ 的前缀：Z = D[0..L), L = 1..h，逐个判
//   (2) Z 不是 D 的前缀：首个失配位 p 唯一，Z = D[0..p)+c 且 c < D[p]
//       ans2 = Σ_{p=0..h} Σ_{c<D[p]} cnt(D[0..p)+c)
//   h = D 的最长前缀且是 a 的子串
//
// ★ 本轮修复（唯一改动点）：后缀树里「某后缀恰好在内部节点终止」
//   上一稿用无终止符的压缩后缀树 ==> 后缀会终止在内部节点，构造出零长边 / 漏叶。
//   本稿在串尾加唯一终止符 c0 = '\x01'（小于所有字母）：
//     - 所有 n+1 个后缀都落在叶子上，任一条边长度 > 0（构造后断言）
//     - 但树里因此多了「含 c0 的串」，它们是 a 的每个后缀各一条：
//         F(W) = 1 + (dep(v) - |W|) + sub(v)     （a+c0 的树里以 W 为前缀的不同串数）
//         occ(W) = leaf(v)                        （W 在 a 中出现次数，= locus 下的叶子数）
//         cnt(W) = F(W) - occ(W)                  ← 含 c0 的那些正好逐个抵消
//   cnt(W) = a 的不同子串中以 W 为前缀的个数（含 W 自身）
#include <bits/stdc++.h>
using namespace std;

static int N;          // |s| = n + 1
static string s;       // a + 终止符
static vector<int> SA_, LCP_;

// ---------------- 后缀数组（倍增，O(n log^2 n)） ----------------
static void buildSA() {
    int nn = N;
    SA_.resize(nn);
    vector<int> rk(nn), tmp(nn);
    for (int i = 0; i < nn; i++) { SA_[i] = i; rk[i] = (unsigned char)s[i]; }
    for (int k = 1;; k <<= 1) {
        const int kk = k;
        const vector<int> &R = rk;
        sort(SA_.begin(), SA_.end(), [&](int x, int y) -> bool {
            if (R[x] != R[y]) return R[x] < R[y];
            int rx = (x + kk < nn) ? R[x + kk] : -1;
            int ry = (y + kk < nn) ? R[y + kk] : -1;
            return rx < ry;
        });
        tmp[SA_[0]] = 0;
        for (int i = 1; i < nn; i++) {
            int x = SA_[i - 1], y = SA_[i], diff;
            if (rk[x] != rk[y]) diff = 1;
            else {
                int rx = (x + kk < nn) ? rk[x + kk] : -1;
                int ry = (y + kk < nn) ? rk[y + kk] : -1;
                diff = (rx != ry);
            }
            tmp[y] = tmp[x] + diff;
        }
        for (int i = 0; i < nn; i++) rk[i] = tmp[i];
        if (rk[SA_[nn - 1]] == nn - 1) break;
        if (kk > nn) break;
    }
}

// ---------------- Kasai LCP：LCP_[i] = lcp(sa[i-1], sa[i]) ----------------
static void buildLCP() {
    int nn = N;
    LCP_.assign(nn, 0);
    vector<int> rk(nn);
    for (int i = 0; i < nn; i++) rk[SA_[i]] = i;
    int h = 0;
    for (int i = 0; i < nn; i++) {
        if (rk[i] == 0) { h = 0; continue; }
        int j = SA_[rk[i] - 1];
        while (i + h < nn && j + h < nn && s[i + h] == s[j + h]) h++;
        LCP_[rk[i]] = h;
        if (h) h--;
    }
}

// ---------------- 显式压缩后缀树（SA + LCP 建树） ----------------
static vector<int> dep, par, ppos;   // 深度 / 父 / 代表后缀起点
static vector<vector<int> > ch;      // 孩子（按首字符升序）
static vector<vector<char> > cch;    // 每个孩子的边首字符
static vector<long long> sumE;       // sub(v) = 子树内边权和
static vector<int> leafcnt;          // 子树叶子数 = occ
static vector<vector<long long> > pd, psum, pcnt;  // 孩子前缀和
static int root;

static int newNode(int d, int p, int ps_) {
    dep.push_back(d); par.push_back(p); ppos.push_back(ps_);
    ch.push_back(vector<int>());
    return (int)dep.size() - 1;
}

static void buildTree() {
    dep.clear(); par.clear(); ppos.clear(); ch.clear();
    root = newNode(0, -1, SA_[0]);
    vector<int> st;
    st.push_back(root);
    for (int i = 0; i < N; i++) {
        int cur = (i == 0) ? 0 : LCP_[i];
        int last = -1;
        while (dep[st.back()] > cur) { last = st.back(); st.pop_back(); }
        if (dep[st.back()] < cur) {
            int u = st.back();
            int mid = newNode(cur, u, ppos[last]);
            ch[u].back() = mid;              // last 必是 u 的最后一个孩子
            ch[mid].push_back(last);
            st.push_back(mid);
        }
        int leaf = newNode(N - SA_[i], st.back(), SA_[i]);
        ch[st.back()].push_back(leaf);
        st.push_back(leaf);
    }
}

static void finishTree() {
    int nn = (int)dep.size();
    cch.assign(nn, vector<char>());
    for (int u = 0; u < nn; u++) {
        int du = dep[u];
        sort(ch[u].begin(), ch[u].end(), [&](int x, int y) -> bool {
            return (unsigned char)s[ppos[x] + du] < (unsigned char)s[ppos[y] + du];
        });
        for (size_t j = 0; j < ch[u].size(); j++) cch[u].push_back(s[ppos[ch[u][j]] + du]);
        // 构造断言：边权必须 > 0（零长边禁止出现）
        for (size_t j = 0; j < ch[u].size(); j++)
            assert(dep[ch[u][j]] > dep[u] && "zero-length edge!");
    }
    // 后序：sumE / leafcnt
    vector<int> order;
    order.reserve(nn);
    vector<int> st2;
    st2.push_back(root);
    while (!st2.empty()) {
        int u = st2.back(); st2.pop_back();
        order.push_back(u);
        for (size_t j = 0; j < ch[u].size(); j++) st2.push_back(ch[u][j]);
    }
    sumE.assign(nn, 0);
    leafcnt.assign(nn, 0);
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i];
        if (ch[u].empty()) leafcnt[u] = 1;
        for (size_t j = 0; j < ch[u].size(); j++) {
            int w = ch[u][j];
            sumE[u] += (long long)(dep[w] - dep[u]) + sumE[w];
            leafcnt[u] += leafcnt[w];
        }
    }
    // 孩子前缀和（按首字符升序）
    pd.assign(nn, vector<long long>());
    psum.assign(nn, vector<long long>());
    pcnt.assign(nn, vector<long long>());
    for (int u = 0; u < nn; u++) {
        int dg = (int)ch[u].size();
        pd[u].assign(dg + 1, 0);
        psum[u].assign(dg + 1, 0);
        pcnt[u].assign(dg + 1, 0);
        for (int j = 0; j < dg; j++) {
            int w = ch[u][j];
            pd[u][j + 1] = pd[u][j] + dep[w];
            psum[u][j + 1] = psum[u][j] + sumE[w];
            pcnt[u][j + 1] = pcnt[u][j] + leafcnt[w];
        }
    }
}

// ---------------- Z 函数（用于 ρ_s = LCP(A, rot_s A)） ----------------
static vector<int> zfunc(const string &t) {
    int nn = (int)t.size();
    vector<int> z(nn, 0);
    if (nn) z[0] = nn;
    int l = 0, r = 0;
    for (int i = 1; i < nn; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < nn && t[z[i]] == t[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    return z;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    string a;
    if (!(cin >> a)) return 0;
    int n = (int)a.size();
    long long q, typ;
    if (!(cin >> q >> typ)) return 0;

    s = a;
    s.push_back((char)1);         // 唯一终止符，小于所有小写字母
    N = n + 1;
    buildSA();
    buildLCP();
    buildTree();
    finishTree();

    string A, AB;
    vector<int> rho, zz;
    for (long long qi = 0; qi < q; qi++) {
        int l, r;
        cin >> l >> r;
        int m = r - l + 1;
        A.assign(a, l - 1, m);
        AB.assign(2 * m, 0);
        for (int i = 0; i < m; i++) { AB[i] = A[i]; AB[i + m] = A[i]; }
        zz = zfunc(AB);
        rho.assign(m, 0);
        for (int i = 0; i < m; i++) rho[i] = min(m, zz[i]);
        zz.clear();

        long long ans = 0;

        // ---- 块 (2)：沿 D = A^∞ 往下走，每步累加「下一字母更小」的分支 ----
        int cur = root, d = 0, p = 0;
        while (true) {
            if (p >= n) break;                 // 长度上限 n，不能再延长
            char c = A[p % m];
            if (d == dep[cur]) {               // locus 恰在节点上
                int k = (int)(lower_bound(cch[cur].begin(), cch[cur].end(), c) - cch[cur].begin());
                ans += (long long)k + pd[cur][k] - (long long)k * (p + 1)
                       + psum[cur][k] - pcnt[cur][k];
            } else {                           // locus 在边内部：只有唯一可延长字符
                char c1 = s[ppos[cur] + d];
                if ((unsigned char)c1 < (unsigned char)c)
                    ans += 1 + (long long)(dep[cur] - (p + 1)) + sumE[cur] - leafcnt[cur];
            }
            // 尝试延长一位
            if (d == dep[cur]) {
                int k = (int)(lower_bound(cch[cur].begin(), cch[cur].end(), c) - cch[cur].begin());
                if (k >= (int)cch[cur].size() || cch[cur][k] != c) break;
                cur = ch[cur][k];
                d = p + 1;
            } else {
                if (s[ppos[cur] + d] == c) d = p + 1;
                else break;
            }
            p++;
        }
        int h = p;

        // ---- 块 (1)：Z = D[0..L), L = 1..h ----
        // 首个失配位 t0 = L + ρ_{L mod m}（t0 < L+m，Lyndon 界）；ρ = m 表示平局
        for (int L = 1; L <= h; L++) {
            int sm = L % m;
            int rhoS = rho[sm];                // min(m, Z_{A+A}[sm])
            if (rhoS >= m) continue;           // 平局不算赢
            int t0 = L + rhoS;
            char x = A[(t0 % L) % m];          // D[t0 mod L]
            char y = A[t0 % m];                // D[t0]
            if ((unsigned char)x < (unsigned char)y) ans++;
        }

        cout << ans << "\n";
    }
    return 0;
}
