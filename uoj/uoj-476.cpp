// UOJ #476 【CTS2019】重复
// 求长度为 m 的串 T 的个数，使 T^inf 中存在至少一个长度 n (=|s|) 的字典序 < s 的片段。
// 答案 = 26^m - #{T : T^inf 的所有长度 n 窗口 >= s}  (mod 998244353)
//
// 做法：求补集。条件 "所有窗口 >= s" 是一个局部自动机约束：
//   维护 s 的 KMP 状态 j（= 文本当前后缀与 s 前缀的最长匹配长度）。
//   读入字符 c 时，所有 k ∈ border-chain(j)（含 k=0，表示空前缀恒匹配）
//   都要求 c >= s_k（k == n 时跳过，整窗已等于 s）。故阈值
//       theta[j] = max{ s_k : k ∈ chain(j), k < n }，chain(j) = {j, fail[j], ... , 0}
//   若 c < theta[j] 则出坏窗口。
//   （注意 k=0 必须在链里：否则从状态 j 读 c 可能漏掉"窗口首字符就偏小"的坏情况。）
//
// 周期一致性：T 是循环串，状态在 m 个字符后必须回到 j0（闭环）。
//   闭环成立时，第 2 份 T 的状态序列与第 1 份逐位相同，因此跨边界的窗口
//   与第 1 份对应位置完全同构 —— 只扫一份 T 就够，不需要 2 倍展开。
//   对 m >= n：读满 m 字符后的 KMP 状态由最后 n 个字符唯一决定、与起点无关，
//   所以闭环的 j0 必然等于真实状态，枚举 j0 不会重复计数（严格成立）。
//   m < n 时该论证不成立（本实现仍走同一 DP，仅为记录推导）。
//
// 复杂度：O(26 * n^2 * m)（每个起点一次 O(26n) × m 的 DP）—— 最坏 n=m=2000
//   约 1.0e11 次加法，不可提交；见 uoj-476.md 的缺口说明。

#include <cstdio>
#include <cstring>
#include <vector>
#include <utility>
#include <algorithm>

static const int MOD = 998244353;
static const int MAXN = 2048;

static int m, n;
static char s[MAXN];
static int fa[MAXN + 1];        // fail / border
static int theta_[MAXN + 1];    // 允许字符下界 (0..25)，-1 表示无约束
static int tr[MAXN + 1][26];    // KMP 转移

int main(void) {
    if (scanf("%d", &m) != 1) return 1;
    if (scanf("%2047s", s) != 1) return 1;
    n = (int)strlen(s);
    for (int i = 0; i < n; ++i) s[i] = (char)(s[i] - 'a');

    // --- KMP fail ---
    fa[0] = -1;
    for (int i = 1; i <= n; ++i) {
        int j = fa[i - 1];
        while (j >= 0 && s[j] != s[i - 1]) j = fa[j];
        fa[i] = j + 1;
    }
    fa[0] = 0;

    // --- 阈值：chain 始终含 k=0 ---
    for (int j = 0; j <= n; ++j) {
        int mx = -1;
        for (int k = j; ; k = fa[k]) {
            if (k < n && s[k] > mx) mx = s[k];
            if (k == 0) break;
        }
        theta_[j] = mx < 0 ? 0 : mx;   // 链里必有 0，故 >= s[0]
    }

    // --- 转移 ---
    for (int j = 0; j <= n; ++j) {
        for (int c = 0; c < 26; ++c) {
            int k = j;
            while (k > 0 && (k == n || s[k] != c)) k = fa[k];
            if (k < n && s[k] == c) ++k;
            tr[j][c] = k;
        }
    }

    std::vector<std::pair<int, int> > adj[MAXN + 1];
    for (int j = 0; j <= n; ++j) {
        static int cnt[MAXN + 1];
        for (int t = 0; t <= n; ++t) cnt[t] = 0;
        for (int c = theta_[j]; c < 26; ++c) cnt[tr[j][c]]++;
        for (int t = 0; t <= n; ++t)
            if (cnt[t]) adj[j].push_back(std::make_pair(t, cnt[t]));
    }

    long long good = 0;
    std::vector<int> cur(n + 1), nxt(n + 1);
    for (int j0 = 0; j0 <= n; ++j0) {
        std::fill(cur.begin(), cur.end(), 0);
        cur[j0] = 1;
        for (int step = 0; step < m; ++step) {
            std::fill(nxt.begin(), nxt.end(), 0);
            for (int j = 0; j <= n; ++j) {
                int v = cur[j];
                if (!v) continue;
                for (size_t e = 0; e < adj[j].size(); ++e) {
                    int t = adj[j][e].first, w = adj[j][e].second;
                    long long add = (long long)v * w % MOD;
                    int x = nxt[t] + (int)add;
                    if (x >= MOD) x -= MOD;
                    nxt[t] = x;
                }
            }
            cur.swap(nxt);
        }
        good += cur[j0];
        if (good >= MOD) good -= MOD;
    }

    long long pw = 1;
    for (int i = 0; i < m; ++i) pw = pw * 26 % MOD;
    long long ans = (pw - good) % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
