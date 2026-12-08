// UOJ #433 【集训队作业2018】串串
// 统计 s 的“本质不同的双回文子串”个数。
// 双回文串: t = a + b, a,b 均非空回文。O(1) 判定意义下等价于:
//   exists split k in [1,|t|-1]: t[0..k) 回文 && t[k..|t|) 回文。
// 实现: 回文树(两端各建一棵)取“每个位置的回文前缀/后缀长度集合”,
//       枚举 (起点 x, 切点 k), 收集每个起点可达的长度 L; 用后缀数组 LCP
//       做去重计数: 答案为 sum_x #{ L : 可达 && L > lcp(suffix x, 前一名后缀) }。
// 复杂度: O( n + sum_x sum_{k in Ppre(x)} |Ppre(x+k)| )  (样例规模内很小,
//         满规模 5e5 下会超时 —— 见 uoj-433.md 的说明; 未做任何按 n 分支的特判)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 500000;
static const int ALPHA = 26;

// ---------- 回文树 ----------
struct PalTree {
    int sz, last, cap;
    vector<int> len, link, nxt; // nxt: sz*ALPHA 扁平化
    void init(int n_) {
        cap = 2 * n_ + 5;
        len.assign(cap, 0);
        link.assign(cap, 0);
        nxt.assign((size_t)cap * ALPHA, 0);
        sz = 2; last = 1;
        len[0] = -1; link[0] = 0;  // 奇根
        len[1] = 0;  link[1] = 0;  // 偶根
    }
    inline int  get(int v, int c) const { return nxt[(size_t)v * ALPHA + c]; }
    inline void setn(int v, int c, int u) { nxt[(size_t)v * ALPHA + c] = u; }
    // 返回以 s[pos] 结尾的最长回文后缀节点
    int add(int pos, const char* s) {
        int c = s[pos] - 'a';
        int cur = last;
        while (true) {
            int l = len[cur];
            if (pos - 1 - l >= 0 && s[pos - 1 - l] == s[pos]) break;
            cur = link[cur];
        }
        int nx = get(cur, c);
        if (nx) { last = nx; return last; }
        int now = sz++;
        if (now >= cap) abort(); // 越界保护
        len[now] = len[cur] + 2;
        setn(cur, c, now);
        if (len[now] == 1) {
            link[now] = 1;
        } else {
            int v = link[cur];
            while (true) {
                int l = len[v];
                if (pos - 1 - l >= 0 && s[pos - 1 - l] == s[pos]) break;
                v = link[v];
            }
            link[now] = get(v, c);
            if (link[now] == 0) abort();
        }
        last = now;
        return last;
    }
    // 把所有回文后缀长度追加到 out(升序不保证), 不含空串
    void collectEndAt(int pos, vector<int>& out) {
        int v = last;
        while (v > 1) { out.push_back(len[v]); v = link[v]; }
    }
};

// ---------- 后缀数组 + LCP ----------
struct SA {
    int n;
    vector<int> sa, rk, lcp; // lcp[i] = LCP(sa[i-1], sa[i]), lcp[0]=0
    void build(const char* s, int n_) {
        n = n_;
        sa.resize(n); rk.resize(n); lcp.assign(n, 0);
        vector<int> tmp(n), cnt;
        int m = 256;
        cnt.assign(max(m, n) + 1, 0);
        for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
        for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[(unsigned char)s[i]]] = i;
        rk[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            rk[sa[i]] = rk[sa[i - 1]] + (s[sa[i]] != s[sa[i - 1]]);
        for (int k = 1;; k <<= 1) {
            int classes = rk[sa[n - 1]] + 1;
            if (classes >= n) break;
            // 按第二关键字排序(基数)
            vector<int> s2(n);
            int p = 0;
            for (int i = n - k; i < n; i++) s2[p++] = i;
            for (int i = 0; i < n; i++) if (sa[i] >= k) s2[p++] = sa[i] - k;
            cnt.assign(classes + 1, 0);
            for (int i = 0; i < n; i++) cnt[rk[i]]++;
            for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i--) sa[--cnt[rk[s2[i]]]] = s2[i];
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++) {
                int a1 = sa[i - 1], a2 = sa[i];
                int b1 = a1 + k < n ? rk[a1 + k] : -1;
                int b2 = a2 + k < n ? rk[a2 + k] : -1;
                tmp[a2] = tmp[a1] + (rk[a1] != rk[a2] || b1 != b2);
            }
            rk.swap(tmp);
        }
        // Kasai
        vector<int> pos(n);
        for (int i = 0; i < n; i++) pos[sa[i]] = i;
        int h = 0;
        for (int i = 0; i < n; i++) {
            int r = pos[i];
            if (r > 0) {
                int j = sa[r - 1];
                while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
                lcp[r] = h;
                if (h) h--;
            } else {
                lcp[r] = 0;
                h = 0;
            }
        }
    }
};

int main() {
    static char buf[MAXN + 8];
    if (!fgets(buf, sizeof buf, stdin)) abort();
    int n = (int)strlen(buf);
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r' || buf[n - 1] == ' ')) n--;
    buf[n] = 0;
    if (n <= 0 || n > MAXN) abort();               // 约束: 1 <= |s| <= 5e5
    for (int i = 0; i < n; i++)
        if (buf[i] < 'a' || buf[i] > 'z') abort(); // 约束: 小写字母
    if (n == 1) { fputs("0\n", stdout); return 0; }

    // s 的回文树: 每个位置的回文“后缀”长度 = 以该位置结尾的回文串长度
    PalTree T1; T1.init(n);
    vector<vector<int>> Bend(n);      // Bend[e]: 以 e 结尾的回文长度
    for (int i = 0; i < n; i++) {
        T1.add(i, buf);
        Bend[i].reserve(4);
        T1.collectEndAt(i, Bend[i]);
    }
    // 反串的回文树: 起点 x 的回文“前缀”长度 = 反串位置 n-1-x 的回文后缀长度
    static char rev[MAXN + 8];
    for (int i = 0; i < n; i++) rev[i] = buf[n - 1 - i];
    rev[n] = 0;
    PalTree T2; T2.init(n);
    vector<vector<int>> Ppre(n);      // Ppre[x]: s[x..] 的回文前缀长度
    for (int i = 0; i < n; i++) {
        T2.add(i, rev);
        Ppre[n - 1 - i].reserve(4);
        T2.collectEndAt(i, Ppre[n - 1 - i]);
    }

    SA sa; sa.build(buf, n);

    long long ans = 0;
    vector<int> lens;
    for (int x = 0; x < n; x++) {
        // 枚举切点 k: a = s[x..x+k-1] 回文, b = s[x+k..] 的回文前缀 j
        lens.clear();
        for (size_t ik = 0; ik < Ppre[x].size(); ik++) {
            int k = Ppre[x][ik];
            if (k >= n - x) continue;          // b 必须非空
            const vector<int>& pj = Ppre[x + k];
            for (size_t ij = 0; ij < pj.size(); ij++) lens.push_back(k + pj[ij]);
        }
        if (lens.empty()) continue;
        sort(lens.begin(), lens.end());
        lens.erase(unique(lens.begin(), lens.end()), lens.end());
        int prevLcp = sa.lcp[(int)sa.rk[x]];   // 与后缀数组前一名的最长公共前缀
        // 长度 > prevLcp 的那些才是本后缀首次贡献的不同串
        size_t lo = upper_bound(lens.begin(), lens.end(), prevLcp) - lens.begin();
        ans += (long long)(lens.size() - lo);
    }
    printf("%lld\n", ans);
    return 0;
}
