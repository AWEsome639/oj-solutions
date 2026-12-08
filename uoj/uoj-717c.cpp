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
// ---------------- 预取：全局字母位置表 + 前缀计数 ----------------
static vector<int> PLIST[26];
static vector<int> PRE[26];

static void buildIndex() {
    for (int c = 0; c < 26; c++) { PLIST[c].clear(); }
    int n = (int)N - 1;
    for (int i = 0; i < n; i++) {
        int c = (int)(unsigned char)s[i] - 'a';
        if (c < 0 || c > 25) { fprintf(stderr, "BADCHAR %d at %d\n", c, i); abort(); }
        PLIST[c].push_back(i);
    }
    for (int c = 0; c < 26; c++) {
        PRE[c].assign(n + 1, 0);
        const vector<int> &P = PLIST[c];
        int k = 0;
        for (int i = 1; i <= n; i++) {
            while (k < (int)P.size() && P[k] < i) k++;
            PRE[c][i] = k;
        }
    }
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
    buildIndex();

    const char *base = a.data();
    // zval/zstamp：只对「例外位」(A[L]==A[0]) 计算，其余位 z 恒为 0（省掉整条 Z 扫描）
    vector<int> zval(n + 2, 0), zstamp(n + 2, 0);
    int curStamp = 0;
    vector<int> AB, zz, rho;      // 仅 Path B 用
    const int PATH_B_MARGIN = 4096;

    for (long long qi = 0; qi < q; qi++) {
        int l, r;
        if (!(cin >> l >> r)) { fprintf(stderr, "BADQUERY %lld\n", qi); abort(); }
        int m = r - l + 1;
        if (l < 1 || r > n || m < 1) { fprintf(stderr, "BADRANGE\n"); abort(); }
        int lo = l - 1;
        const char *A = base + lo;

        long long ans = 0;

        // ---- 块 (2)：沿 D = A^∞ 往下走（去掉每步的 p%m 除法，改为增量下标） ----
        int cur = root, d = 0, p = 0, sm = 0;
        while (true) {
            if (p >= n) break;                 // 长度上限 n，不能再延长
            char c = A[sm];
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
            if (++sm == m) sm = 0;
        }
        int h = p;
        if (h > n) { fprintf(stderr, "BAD h\n"); abort(); }

        // ---- 块 (1)：Z = D[0..L), L = 1..h ----
        // ρ_s = min(m, LCP(A^∞, shift_s A^∞))。关键：ρ_s ≥ 1 ⟺ A[s] == A[0]。
        // 于是把 L∈[1,min(h,m-1)] 拆成「ρ=0 的大批」（项 = [A[0] < A[L]]，用全局前缀计数 O(1) 合批）
        // 与「ρ≥1 的例外」（只在这些位跑 Z 递推），两者不重不漏。
        bool pathB = (h > m) && ((long long)h - m > PATH_B_MARGIN);
        if (pathB) {
            // 罕见路径（h 远大于 m）：保持原全量 Z + 原式，避免病态数据退化
            AB.assign(2 * m, 0);
            for (int i = 0; i < m; i++) { AB[i] = A[i]; AB[i + m] = A[i]; }
            zz = zfunc(string(AB.begin(), AB.end()));
            rho.assign(m, 0);
            for (int i = 0; i < m; i++) rho[i] = min(m, zz[i]);
            for (int L = 1; L <= h; L++) {
                int sm2 = L % m;
                int rhoS = rho[sm2];
                if (rhoS >= m) continue;
                long long t0 = (long long)L + rhoS;
                char x = A[(int)(t0 % L) % m];
                char y = A[(int)(t0 % m)];
                if ((unsigned char)x < (unsigned char)y) ans++;
            }
        } else {
            int nmain = (h < m - 1) ? h : (m - 1);     // L = 1..min(h, m-1)
            if (nmain > 0) {
                int ci = (int)(unsigned char)A[0] - 'a';
                int hi = lo + nmain;
                // (a) ρ=0 大批：项 = [A[L] > A[0]]，即位置 p∈[lo+1, hi] 里 a[p] > a[lo] 的个数
                long long naive = 0;
                for (int c = ci + 1; c < 26; c++)
                    naive += (long long)PRE[c][hi + 1] - PRE[c][lo + 1];
                ans += naive;
                // (b) 例外：a[p] == A[0] 的位置，逐个精确算 ρ_L 与该位的真实项
                const vector<int> &P = PLIST[ci];
                int from = (int)(lower_bound(P.begin(), P.end(), lo + 1) - P.begin());
                curStamp++;
                int wl = 0, wr = -1;                   // Z 窗口 [wl, wr]
                for (int t = from; t < (int)P.size() && P[t] <= hi; t++) {
                    int L = P[t] - lo;                 // 1 <= L <= nmain <= m-1
                    int zi;
                    if (L <= wr) {
                        int v = (zstamp[L - wl] == curStamp) ? zval[L - wl] : 0;
                        int capw = wr - L + 1;
                        zi = (v < capw) ? v : capw;
                    } else zi = 0;
                    {   // 沿 A^∞ 扩展（上限 m：到 m 即为「平局」）
                        int j = L + zi;
                        while (zi < m) {
                            int ji = (j < m) ? j : (j - m);
                            if ((unsigned char)A[zi] != (unsigned char)A[ji]) break;
                            zi++; j++;
                        }
                    }
                    zval[L] = zi; zstamp[L] = curStamp;
                    if (L + zi - 1 > wr) { wl = L; wr = L + zi - 1; }
                    if (zi >= m) continue;             // 平局不算赢
                    int t0 = L + zi;                   // 首个失配位
                    int xm = (zi < L) ? zi : (zi % L);
                    int ym = (t0 < m) ? t0 : (t0 - m);
                    if ((unsigned char)A[xm] < (unsigned char)A[ym]) ans++;
                }
            }
            // L ∈ (m, h]：至多 PATH_B_MARGIN 个，逐个算（此处 L<2m 不保证，故用真取模）
            for (long long L = (long long)((m > nmain) ? m : nmain) + 1; L <= h; L++) {
                int sm2 = (int)(L % m);
                int zs = 0;
                while (zs < m) {
                    int ji = sm2 + zs; if (ji >= m) ji -= m;
                    if ((unsigned char)A[zs] != (unsigned char)A[ji]) break;
                    zs++;
                }
                if (zs >= m) continue;
                long long t0 = L + zs;
                char x = A[(int)(t0 % L) % m];
                char y = A[(int)(t0 % m)];
                if ((unsigned char)x < (unsigned char)y) ans++;
            }
        }

        cout << ans << "\n";
    }
    return 0;
}
