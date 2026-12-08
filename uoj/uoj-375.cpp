// UOJ #375 【ZJOI2018】迷宫
// 模型：答案 = 语言 L = { w in [0,m)^* : val_m(w) ≡ 0 (mod K) } 的最小 DFA 状态数。
// 该校验实现：对 K 个余数状态做可达性 + Moore 划分细化（精确但 O(K*m)），只对小数据点有效。
// 形态：标准 IO + main。main 只读 stdin。超出实现能力时 abort()（见 md 说明）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef unsigned long long ull;

// 实现上限（超限即 abort，绝不静默输出错误答案）
static const ull MAX_K = 200000;          // 状态数上限
static const ull MAX_WORK = 20000000ULL; // K * min(m,K) 上限

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        ull m, K;
        if (scanf("%llu %llu", &m, &K) != 2) return 0;
        if (K == 1) { printf("1\n"); continue; }
        if (K > MAX_K) abort();
        ull L = (m < K) ? m : K;
        if ((double)K * (double)L > (double)MAX_WORK) abort();
        int n = (int)K;
        ull mm = m % K;                 // 防 m*r 溢出（m 可达 1e18）

        // ---- 1. 可达性：从 0 出发，转移 r -> (m*r+d) mod K, d in [0,m) ----
        std::vector<char> reach(n, 0);
        std::vector<int> st;
        reach[0] = 1; st.push_back(0);
        if (m >= K) {                        // 一次 digit 覆盖全部余数
            for (int i = 0; i < n; i++) reach[i] = 1;
            st.clear();
            for (int i = 0; i < n; i++) st.push_back(i);
        } else {
            while (!st.empty()) {
                int r = st.back(); st.pop_back();
                ull base = (mm * (ull)r) % K;
                for (ull d = 0; d < m; d++) {
                    int to = (int)((base + d) % K);
                    if (!reach[to]) { reach[to] = 1; st.push_back(to); }
                }
            }
        }

        // ---- 2. Moore 划分细化（只在可达状态上）----
        std::vector<int> cls(n, 0), ncls(n, 0);
        for (int r = 0; r < n; r++) cls[r] = (r == 0) ? 1 : 0;   // 接受类 = 唯一顶点 1
        int nb = 2;
        std::vector<int> idx; // 可达状态列表
        for (int r = 0; r < n; r++) if (reach[r]) idx.push_back(r);

        std::vector<ull> key;                 // 每状态一个可比较的签名
        std::vector<int> order;
        for (int itcnt = 0; itcnt <= n + 5; itcnt++) {
            // 签名：把 (cls[r], cls[(m*r+d) mod K] for d<L) 用“排序取 rank”比较
            // 用向量比较：构造 order 排序后按相同向量赋同一新 id
            int sz = (int)idx.size();
            // 用 (cls[r], base) 做两段：先把 (m*r mod K) 相同的归一起，再比长度 L 的窗口
            // 简洁做法：L <= 2e5 时直接逐位比较，代价 O(|R| * L * log)
            std::vector<std::vector<int> > vec(sz);
            for (int i = 0; i < sz; i++) {
                int r = idx[i];
                vec[i].reserve(L + 1);
                vec[i].push_back(cls[r]);
                ull base = (mm * (ull)r) % K;
                for (ull d = 0; d < L; d++) vec[i].push_back(cls[(int)((base + d) % K)]);
            }
            std::vector<int> ord(sz);
            for (int i = 0; i < sz; i++) ord[i] = i;
            std::sort(ord.begin(), ord.end(), [&](int a, int b) { return vec[a] < vec[b]; });
            int cur = -1;
            for (int t = 0; t < sz; t++) {
                if (t == 0 || vec[ord[t]] != vec[ord[t - 1]]) cur++;
                ncls[idx[ord[t]]] = cur;
            }
            int newnb = cur + 1;
            if (newnb == nb) { for (int r : idx) cls[r] = ncls[r]; nb = newnb; break; }
            for (int r : idx) cls[r] = ncls[r];
            nb = newnb;
        }
        printf("%d\n", nb);
    }
    return 0;
}
