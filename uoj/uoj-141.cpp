// UOJ #141 【UER #4】量子态的棋盘
//
// 模型 ------------------------------------------------------------------
// 格 (i,j) 被 h 个球经过；第 1 次按初始方向走，之后逐次反向，所以
//   初始值 = 1 (向右) : 向右 ceil(h/2) 个, 向下 floor(h/2) 个
//   初始值 = -1(向下) : 向右 floor(h/2) 个, 向下 ceil(h/2) 个
// h 只取决于 (n,m,K,棋盘) —— 转子-路由器在 DAG 上满足交换律(ablian):
// 每条边上的球数由守恒唯一确定, 与球的顺序无关。故按对角线拓扑序即可求。
//   h(1,1)=K, h(i,j)=R(i,j-1)+D(i-1,j)
// 若 h 为偶数, 两种初始值给出完全相同的流量 => 该格贡献因子 2, 流量不变。
//
// 计数 ------------------------------------------------------------------
// 状态 = 当前对角线各格的 h (<=10 个数), 外加"已接到球数" c。
// 逐格决定初始值(奇 h 才有 2 种互异结果), 推出下一对角线, 累加边界出口。
// 答案 = 满足 L<=c<=R 的棋盘个数; 已知 c 只落在常数值附近 O(n+m) 的窗口内,
// 故用 (状态,c) 哈希表, 最后按 c 聚合做前缀和。
// -----------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <array>
#include <unordered_map>

using namespace std;

static const int MOD = 998244353;

struct Key {
    unsigned long long h[10];
    int len;
    long long c;
    bool operator==(const Key &o) const {
        if (len != o.len || c != o.c) return false;
        for (int i = 0; i < len; i++) if (h[i] != o.h[i]) return false;
        return true;
    }
};

struct KeyHash {
    size_t operator()(const Key &k) const {
        unsigned long long x = 1469598103934665603ULL;
        for (int i = 0; i < k.len; i++) {
            unsigned long long v = k.h[i] + 0x9e3779b97f4a7c15ULL;
            v ^= v >> 33; v *= 0xff51afd7ed558ccdULL; v ^= v >> 33;
            x ^= v + 0x9e3779b97f4a7c15ULL + (x << 6) + (x >> 2);
            x *= 1099511628211ULL;
        }
        x ^= (unsigned long long)k.c + 0x9e3779b97f4a7c15ULL + (x << 6) + (x >> 2);
        x *= 1099511628211ULL;
        x ^= (unsigned long long)k.len * 2654435761ULL;
        return (size_t)x;
    }
};

int main() {
    int n, m;
    long long K;
    if (scanf("%d %d %lld", &n, &m, &K) != 3) return 0;
    char buf[64];
    int rowBasket[16], colBasket[16];
    scanf("%63s", buf);
    for (int i = 1; i <= n; i++) rowBasket[i] = buf[i - 1] - '0';
    scanf("%63s", buf);
    for (int j = 1; j <= m; j++) colBasket[j] = buf[j - 1] - '0';

    int Q;
    scanf("%d", &Q);
    vector<long long> ql(Q), qr(Q);
    for (int t = 0; t < Q; t++) scanf("%lld %lld", &ql[t], &qr[t]);

    // ---- 对角线 DP ----
    // 对角线 k: 格 (i, k-i), i in [lo_k, hi_k]
    unordered_map<Key, int, KeyHash> cur, nxt;
    cur.reserve(64); nxt.reserve(1 << 12);

    {
        Key k0;
        memset(&k0, 0, sizeof(k0));
        k0.len = 1; k0.h[0] = (unsigned long long)K; k0.c = 0;
        cur[k0] = 1;
    }

    for (int k = 2; k <= n + m; k++) {
        int lo = max(1, k - m), hi = min(n, k - 1);
        int L = hi - lo + 1;                 // 当前对角线格数
        int nlo = max(1, k + 1 - m), nhi = min(n, k);   // 下一对角线
        int NL = (k + 1 <= n + m) ? (nhi - nlo + 1) : 0;

        nxt.clear();
        for (auto &it : cur) {
            const Key &st = it.first;
            int baseCnt = it.second;
            // 奇 h 的格才有选择
            int oddPos[10], noc = 0;
            int evenMul = 1;
            for (int p = 0; p < L; p++) {
                if (st.h[p] & 1ULL) oddPos[noc++] = p;
                else evenMul = (int)((long long)evenMul * 2 % MOD);
            }
            int combos = 1 << noc;
            unsigned long long R[10], D[10];
            for (int mask = 0; mask < combos; mask++) {
                for (int p = 0; p < L; p++) {
                    unsigned long long h = st.h[p];
                    int bit;
                    if (h & 1ULL) {
                        int idx = 0;
                        while (oddPos[idx] != p) idx++;
                        bit = (mask >> idx) & 1;
                    } else bit = 0;   // 偶数: 两种取值等价
                    R[p] = bit ? ((h + 1) >> 1) : (h >> 1);
                    D[p] = h - R[p];
                }
                // 累加边界出口
                long long addc = 0;
                for (int p = 0; p < L; p++) {
                    int i = lo + p, j = k - i;
                    if (j == m && rowBasket[i]) addc += (long long)R[p];
                    if (i == n && colBasket[j]) addc += (long long)D[p];
                }
                if (NL == 0) {
                    Key nk;
                    memset(&nk, 0, sizeof(nk));
                    nk.len = 0; nk.c = st.c + addc;
                    int &slot = nxt[nk];
                    slot = (int)((slot + (long long)baseCnt * evenMul) % MOD);
                } else {
                    unsigned long long nh[12];
                    for (int t = 0; t < NL; t++) {
                        int i = nlo + t;
                        unsigned long long v = 0;
                        // R(i, k-i) : diag k 上的 (i,j=i?)
                        int pR = i - lo;          // 格 (i, k-i)
                        if (pR >= 0 && pR < L) v += R[pR];
                        int pD = (i - 1) - lo;    // 格 (i-1, k+1-i)
                        if (pD >= 0 && pD < L) v += D[pD];
                        nh[t] = v;
                    }
                    Key nk;
                    memset(&nk, 0, sizeof(nk));
                    nk.len = NL;
                    for (int t = 0; t < NL; t++) nk.h[t] = nh[t];
                    nk.c = st.c + addc;
                    int &slot = nxt[nk];
                    slot = (int)((slot + (long long)baseCnt * evenMul) % MOD);
                }
            }
        }
        cur.swap(nxt);
    }

    // ---- 按 c 聚合 (最后一步 len=0, 只剩 c) ----
    vector<pair<long long, int> > agg;
    for (auto &it : cur) agg.push_back(make_pair(it.first.c, it.second));
    sort(agg.begin(), agg.end());
    vector<long long> vals;
    vector<int> pref;   // pref[t] = sum of counts over vals[0..t-1]  (cumulative)
    {
        pref.push_back(0);
        size_t t = 0;
        while (t < agg.size()) {
            long long cc = agg[t].first;
            int acc = 0;
            while (t < agg.size() && agg[t].first == cc) {
                acc = (int)((acc + (long long)agg[t].second) % MOD);
                t++;
            }
            vals.push_back(cc);
            pref.push_back((int)((pref.back() + (long long)acc) % MOD));
        }
    }
    // pref[t] = sum over vals[0..t-1]; vals sorted
    for (int t = 0; t < Q; t++) {
        long long L = ql[t], R = qr[t];
        long long ans = 0;
        // count with L <= c <= R
        // = (sum c<=R) - (sum c<L)
        long long sR = 0, sL = 0;
        for (size_t u = 0; u < vals.size(); u++) {
            if (vals[u] <= R) sR = pref[u + 1];
            if (vals[u] < L) sL = pref[u + 1];
        }
        ans = ((sR - sL) % MOD + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
