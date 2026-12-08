// UOJ #418 【集训队作业2018】三角形
// 标准 IO，必须 main。
// 做法：子树资源峰值 DP。
//   设 f[v] = 仅用 v 的子树把 w_v 个石子放到 v 上所需的最少石子数。
//   放 v 前必须让每个孩子 c 同时"满"（占 w_c），而造出 c 满的过程峰值是 f[c]；
//   先处理 c 的孩子，c 满之后其子树内其余石子可全部收回，只有 w_c 留在 c 上。
//   于是按顺序处理孩子：到第 k 个孩子时峰值 = 已留前缀和 + f[c_k]；
//   全部孩子满后还要 w_v + Σ w_c 个石子才能放 v。
//   邻居交换论证：f[c]-w[c] 降序排列最优。
// f[v] = max( max_k(S_{k-1} + f[c_k]), w_v + S ), S = Σ w_c。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

int main() {
    size_t cap = 1 << 20, len = 0;
    char *buf = (char *)malloc(cap);
    if (!buf) return 1;
    for (;;) {
        if (len == cap) {
            cap <<= 1;
            char *nb = (char *)realloc(buf, cap);
            if (!nb) { free(buf); return 1; }
            buf = nb;
        }
        size_t got = fread(buf + len, 1, cap - len, stdin);
        len += got;
        if (got == 0) break;
    }
    size_t p = 0;
    auto nextLong = [&](long long &out) -> bool {
        while (p < len && (buf[p] < '0' || buf[p] > '9') && buf[p] != '-') ++p;
        if (p >= len) return false;
        bool neg = false;
        if (buf[p] == '-') { neg = true; ++p; }
        long long v = 0;
        while (p < len && buf[p] >= '0' && buf[p] <= '9') { v = v * 10 + (buf[p] - '0'); ++p; }
        out = neg ? -v : v;
        return true;
    };

    long long T = 0, n = 0;
    if (!nextLong(T)) { free(buf); return 0; }
    if (!nextLong(n)) { free(buf); return 0; }
    int N = (int)n;

    std::vector<int> head(N + 1, -1), nxt(N + 1, -1);
    for (int i = 2; i <= N; ++i) {
        long long x = 0;
        if (!nextLong(x)) { free(buf); return 0; }
        int par = (int)x;
        if (par < 1) par = 1;          // 防御：理论上 p_i>=1
        if (par >= i) par = i - 1;     // 防御：理论上 p_i<i
        nxt[i] = head[par];
        head[par] = i;
    }
    std::vector<long long> w(N + 1, 0), f(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        long long x = 0;
        if (!nextLong(x)) { free(buf); return 0; }
        w[i] = x;
    }
    free(buf);

    std::vector<int> ch;
    for (int i = N; i >= 1; --i) {
        ch.clear();
        for (int c = head[i]; c != -1; c = nxt[c]) ch.push_back(c);
        if (ch.size() > 1) {
            std::sort(ch.begin(), ch.end(), [&](int a, int b) {
                long long ka = f[a] - w[a], kb = f[b] - w[b];
                if (ka != kb) return ka > kb;
                return a < b;
            });
        }
        long long s = 0, best = 0;
        for (size_t k = 0; k < ch.size(); ++k) {
            int c = ch[k];
            long long cand = s + f[c];
            if (cand > best) best = cand;
            s += w[c];
        }
        long long full = w[i] + s;
        f[i] = best > full ? best : full;
    }

    // 输出：一行 n 个正整数
    size_t ocap = (size_t)N * 21 + 32;
    char *ob = (char *)malloc(ocap);
    if (!ob) return 1;
    size_t ol = 0;
    for (int i = 1; i <= N; ++i) {
        char tmp[24];
        int tl = 0;
        long long v = f[i];
        if (v == 0) tmp[tl++] = '0';
        while (v > 0) { tmp[tl++] = char('0' + (int)(v % 10)); v /= 10; }
        if (i > 1) ob[ol++] = ' ';
        while (tl > 0) ob[ol++] = tmp[--tl];
    }
    ob[ol++] = '\n';
    fwrite(ob, 1, ol, stdout);
    free(ob);
    return 0;
}
