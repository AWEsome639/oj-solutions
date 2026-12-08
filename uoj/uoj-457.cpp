// UOJ #457 【WC2019】数树
// 标准 IO（附件只有 ex_tree*.in/ans，无 grader.cpp / *.h）
// op=0: 统计两树公共边数 m，答案 y^(n-m)
// op=1: 对蓝树做 O(n) 树形 DP（子集反演展开 y^{n-|common|}）
// op=2: 森林计数 -> 复合 T/(1-T) -> Lagrange 反演 -> O(n) 系数递推

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <utility>

typedef long long i64;
typedef unsigned long long u64;

static const i64 MODN = 998244353;

static i64 pw(i64 b, i64 e) {
    b %= MODN;
    if (b < 0) b += MODN;
    i64 r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MODN;
        b = b * b % MODN;
        e >>= 1;
    }
    return r;
}

static i64 inverse(i64 a) { return pw(a, MODN - 2); }

int main() {
    int n = 0, op = 0;
    i64 y = 1;
    if (scanf("%d %lld %d", &n, &y, &op) != 3) return 0;
    y %= MODN;

    i64 yn = pw(y, (i64)n);

    if (op == 0) {
        int m1 = (n - 1 > 0 ? n - 1 : 0);
        std::vector<i64> e1((size_t)m1), e2((size_t)m1);
        auto key = [&](int a, int b) -> i64 {
            if (a > b) { int t = a; a = b; b = t; }
            return (i64)a * (i64)(n + 1) + (i64)b;
        };
        for (int i = 0; i < m1; i++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) return 0;
            e1[(size_t)i] = key(a, b);
        }
        for (int i = 0; i < m1; i++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) return 0;
            e2[(size_t)i] = key(a, b);
        }
        std::sort(e1.begin(), e1.end());
        std::sort(e2.begin(), e2.end());
        int common = 0;
        size_t i = 0, j = 0;
        while (i < e1.size() && j < e2.size()) {
            if (e1[i] == e2[j]) { common++; i++; j++; }
            else if (e1[i] < e2[j]) i++;
            else j++;
        }
        printf("%lld\n", pw(y, (i64)(n - common)));
        return 0;
    }

    if (op == 1) {
        // y==1: 每个 (红,蓝) 只有 1 种赋值，答案 = n^{n-2}
        if (y == 1) {
            printf("%lld\n", pw((i64)n, (i64)(n - 2)));
            return 0;
        }
        std::vector<int> head((size_t)n + 1, 0), nxt((size_t)(2 * (n - 1) + 2), 0),
            to((size_t)(2 * (n - 1) + 2), 0);
        int ec = 0;
        auto addEdge = [&](int u, int v) {
            ec++; to[(size_t)ec] = v; nxt[(size_t)ec] = head[(size_t)u]; head[(size_t)u] = ec;
        };
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) return 0;
            addEdge(a, b); addEdge(b, a);
        }
        i64 c = (1 - y % MODN + MODN) % MODN * inverse(y % MODN) % MODN; // (1-y)/y
        i64 nn = n % MODN;
        // 迭代 BFS 定序，逆序合并
        std::vector<int> par((size_t)n + 1, 0), order;
        order.reserve((size_t)n);
        std::vector<char> vis((size_t)n + 1, 0);
        std::vector<int> st;
        st.push_back(1); vis[1] = 1; par[1] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            order.push_back(u);
            for (int e = head[(size_t)u]; e; e = nxt[(size_t)e]) {
                int v = to[(size_t)e];
                if (!vis[(size_t)v]) { vis[(size_t)v] = 1; par[(size_t)v] = u; st.push_back(v); }
            }
        }
        std::vector<i64> A((size_t)n + 1, 1), B((size_t)n + 1, 1);
        for (int idx = (int)order.size() - 1; idx >= 1; idx--) {
            int u = order[(size_t)idx];
            int p = par[(size_t)u];
            i64 t = (c % MODN * A[(size_t)u] % MODN + nn * B[(size_t)u] % MODN) % MODN;
            B[(size_t)p] = (B[(size_t)p] * t % MODN + c % MODN * A[(size_t)p] % MODN * B[(size_t)u] % MODN) % MODN;
            A[(size_t)p] = A[(size_t)p] * t % MODN;
        }
        i64 ans = yn * B[1] % MODN * inverse(nn) % MODN;
        printf("%lld\n", ans % MODN);
        return 0;
    }

    // op == 2
    if (y == 1) {
        printf("%lld\n", pw((i64)n, (i64)(2 * n - 4)));
        return 0;
    }
    {
        i64 c = (1 - y + MODN) % MODN * inverse(y) % MODN; // (1-y)/y
        i64 nn = n % MODN;
        // mu = n^2 / c
        i64 mu = nn * nn % MODN * inverse(c) % MODN;
        // inv[1..n]
        std::vector<i64> iv((size_t)n + 1, 0);
        if (n >= 1) iv[1] = 1;
        for (int i = 2; i <= n; i++)
            iv[(size_t)i] = (MODN - (MODN / i) * iv[(size_t)(MODN % i)] % MODN) % MODN;
        // E(t) = exp(n t + mu t/(1-t))，系数 e_0..e_{n-1}
        // (1-t)^2 E' = E*(n(1-t)^2 + mu)
        std::vector<i64> e((size_t)n + 2, 0);
        e[0] = 1;
        for (int k = 0; k + 1 <= n - 1; k++) {
            i64 em1 = (k - 1 >= 0 ? e[(size_t)(k - 1)] : 0);
            i64 em2 = (k - 2 >= 0 ? e[(size_t)(k - 2)] : 0);
            i64 val = ((nn + mu + 2LL * k) % MODN) * e[(size_t)k] % MODN;
            val = (val - ((2LL * nn + k - 1) % MODN + MODN) % MODN * em1 % MODN + MODN) % MODN;
            val = (val + nn * em2) % MODN;
            e[(size_t)(k + 1)] = val % MODN * iv[(size_t)(k + 1)] % MODN;
        }
        // C = [t^{n-1}] (1-t)^{-2} E(t) = sum_{i=0}^{n-1} e_i * (n-i)
        i64 C = 0;
        for (int i = 0; i <= n - 1; i++)
            C = (C + e[(size_t)i] * ((nn - i) % MODN + MODN)) % MODN;
        // ans = y^n * n^{-4} * c^n * n! * mu * n^{-1} * C
        i64 fact = 1;
        for (int i = 2; i <= n; i++) fact = fact * i % MODN;
        i64 invn = inverse(nn);
        i64 ans = yn;
        ans = ans * pw(invn, 4) % MODN;
        ans = ans * pw(c, (i64)n) % MODN;
        ans = ans * fact % MODN;
        ans = ans * mu % MODN;
        ans = ans * invn % MODN;
        ans = ans * C % MODN;
        printf("%lld\n", ans % MODN);
        return 0;
    }
}
