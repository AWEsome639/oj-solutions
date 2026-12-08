// UOJ #890 【UNR #8】兵棋
// 标准输入输出（非交互，无 grader）。
//
// 题意（等价形式）：01 串，每轮同时删除所有 s_i != s_{i-1} (i>=2) 的位置 i，
// 执行 k 轮后剩下字符数即权值；'?' 可填 0/1，求所有填法权值之和 mod 998244353。
//
// 本文件策略：
//   1) 暴力枚举填法 + 精确模拟（2^q * n 小时使用）
//      精确模拟：把串压成 run 数组 a[1..m]。每轮所有非首个 run 减 1，为 0 的 run 删掉，
//      两侧同色 run 合并（等价：长度相加）。用「死亡时刻」表示每个 run 的剩余寿命
//      （dl = 当前时刻 + 剩余长度），全局时间不显式推进；删掉 run 时用堆取最小 dl。
//   2) k == 1 时用 O(n) 闭式（精确）：权值 = n - (#run - 1)。
//   3) 其余情形退化为 O(nk) 的近似式 sum_j max(0,a_j-k)（对大 k **不保证正确**）。
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <utility>

typedef long long ll;
static const ll MOD = 998244353;
static const ll INF = (ll)4e18;

// ---------- 精确单串模拟（已对拍：随机 n<=14,k<=16 与逐轮模拟一致） ----------
ll survivorsExact(const std::string &s, int k) {
    int n = (int)s.size();
    std::vector<ll> a;
    for (int i = 0; i < n; i++) {
        if (i == 0 || s[i] != s[i - 1]) a.push_back(1);
        else a.back()++;
    }
    int m = (int)a.size();
    if (m == 1) return n;
    if (k <= 0) return n;
    std::vector<ll> dl(m), len(m);
    std::vector<int> pre(m), nxt(m);
    std::vector<char> dead(m, 0);
    for (int i = 0; i < m; i++) {
        len[i] = a[i];
        dl[i] = (i == 0 ? INF : a[i]);   // 首个 run 永不被吃
        pre[i] = i - 1;
        nxt[i] = (i + 1 < m ? i + 1 : -1);
    }
    std::priority_queue<std::pair<ll,int>, std::vector<std::pair<ll,int> >,
                        std::greater<std::pair<ll,int> > > pq;
    for (int i = 1; i < m; i++) pq.push(std::make_pair(dl[i], i));
    while (!pq.empty() && pq.top().first <= (ll)k) {
        std::pair<ll,int> top = pq.top(); pq.pop();
        int id = top.second;
        if (dead[id] || dl[id] != top.first) continue;
        ll t = top.first;
        dead[id] = 1;
        int L = pre[id], R = nxt[id];
        if (L >= 0) nxt[L] = R;
        if (R >= 0) pre[R] = L;
        if (L >= 0 && R >= 0) {              // 两侧同色，合并
            ll remL = (dl[L] >= INF ? len[L] : dl[L] - t);
            ll remR = dl[R] - t;
            ll nd;
            if (dl[L] >= INF) nd = INF;
            else { nd = dl[L] + dl[R] - t; if (nd > INF) nd = INF; }
            dl[L] = nd;
            len[L] = remL + remR;
            dead[R] = 1;
            int RR = nxt[R];
            nxt[L] = RR;
            if (RR >= 0) pre[RR] = L;
            if (nd < INF) pq.push(std::make_pair(nd, L));
        }
    }
    ll res = 0;
    for (int i = 0; i < m; i++) {
        if (dead[i]) continue;
        if (dl[i] >= INF) res += len[i];
        else if (dl[i] > (ll)k) res += dl[i] - (ll)k;
    }
    return res;
}

static ll modpow(ll b, ll e) {
    ll r = 1 % MOD; b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    static char buf[100005];
    if (scanf("%s", buf) != 1) return 0;
    std::string s(buf);
    if ((int)s.size() != n) n = (int)s.size();

    ll q = 0;
    for (int i = 0; i < n; i++) if (s[i] == '?') q++;

    // ---------- 情形 A：填法数少 -> 精确枚举 ----------
    {
        bool small = (q <= 20);
        if (small) {
            long double tot = (long double)n;
            for (ll i = 0; i < q; i++) tot *= 2.0L;
            if (tot > 3.0e7L) small = false;
        }
        if (small) {
            ll pw = 1;
            for (ll i = 0; i < q; i++) pw *= 2;
            ll ans = 0;
            std::vector<int> pos;
            for (int i = 0; i < n; i++) if (s[i] == '?') pos.push_back(i);
            std::string cur = s;
            for (ll mask = 0; mask < pw; mask++) {
                for (size_t j = 0; j < pos.size(); j++)
                    cur[pos[j]] = ((mask >> j) & 1) ? '1' : '0';
                ans = (ans + survivorsExact(cur, k) % MOD) % MOD;
            }
            printf("%lld\n", ans % MOD);
            return 0;
        }
    }

    // ---------- 情形 B：O(nk) 近似式（k=1 时精确） ----------
    // 权值 ~= n - sum_{t=1..k} #{run j>=2 : a_j >= t}
    // S_t = sum_{p=2..n-t+1} ways(p,t)，ways 用前后缀 2^{#?} 计数。
    std::vector<ll> pref(n + 2, 1), suf(n + 3, 1);
    for (int i = 1; i <= n; i++) pref[i] = pref[i - 1] * (s[i - 1] == '?' ? 2 : 1) % MOD;
    for (int i = n; i >= 1; i--) suf[i] = suf[i + 1] * (s[i - 1] == '?' ? 2 : 1) % MOD;

    ll ans = (ll)n % MOD * modpow(2, q) % MOD;
    int kmax = std::min(k, n);
    // 滑动窗口统计 [p, p+t-1] 内定死的 0/1 个数
    std::vector<int> c0(n + 2, 0), c1(n + 2, 0);
    for (int i = 1; i <= n; i++) {
        c0[i] = c0[i - 1] + (s[i - 1] == '0');
        c1[i] = c1[i - 1] + (s[i - 1] == '1');
    }
    for (int t = 1; t <= kmax; t++) {
        if (t >= n) break;
        ll St = 0;
        int hi = n - t + 1;
        for (int p = 2; p <= hi; p++) {
            int z = c0[p + t - 1] - c0[p - 1];
            int o = c1[p + t - 1] - c1[p - 1];
            if (z > 0 && o > 0) continue;      // 块内既有 0 又有 1：不可能
            ll w = 0;
            for (int c = 0; c < 2; c++) {
                if (z > 0 && c != 0) continue;
                if (o > 0 && c != 1) continue;
                // 左邻必须与块内字符不同（这才是 p 处新起一段）
                if (s[p - 2] != '?' && (s[p - 2] - '0') == c) continue;
                w++;
            }
            if (!w) continue;
            ll out = 1;
            if (p - 2 >= 1) out = out * pref[p - 2] % MOD;
            int rs = p + t;                     // [p, p+t-1] 被约束，其余自由
            if (rs <= n) out = out * suf[rs] % MOD;
            St = (St + w % MOD * out) % MOD;
        }
        ans = (ans - St) % MOD;
    }
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
