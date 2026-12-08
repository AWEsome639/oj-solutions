// UOJ #137 【UER #3】开学前的日历  —— 标准 IO
//
// 做法：
//   操作 (v,u,k) 给格 (r,c) 加 C(j,i)，其中 i=r-v, j=(r-v)+(c-u)，条件 j>=k。
//   记 D 为 Pascal 步算子 (DA)[r][c] = A[r-1][c] + A[r][c-1]（越界取 0）。
//   以 M_k 记 "参数 k 的操作在 (v,u) 上的计数"。
//   一个 (v,u,k) 的贡献 = 从 (v,u) 出发、只从第 k 条斜线开始的数据 =
//       D^k (以 (v,u) 为源的满锥)
//   而 "以 M_k 为源的满锥" 与 D 可交换，故
//       答案 F = Cone( H ),   H = sum_{k>=0} D^k M_k,   Cone(A)[r][c]=A[r][c]+Cone[r-1][c]+Cone[r][c-1]
//   H 用 S_k = M_k + D S_{k+1} 从 k=maxk 倒推一次得到，再做一遍 Cone。
//   复杂度 O(q + (maxk+1)*n*m)，maxk < n+m <= 600，n*m <= 9e4。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>

typedef unsigned long long u64;
static const int MOD = 998244353;

int main() {
    int n, m, q;
    u64 x0;
    if (scanf("%d %d %d %llu", &n, &m, &q, &x0) != 4) return 0;
    const int W = m + 1;
    const size_t NM = (size_t)(n + 1) * (size_t)(m + 1);

    std::vector<int> ops((size_t)q);
    std::vector<int> kk((size_t)q);
    std::vector<int> kcnt((size_t)(n + m + 2), 0);

    u64 x = x0;
    int maxk = 0;
    const int nm1 = n + m;
    const u64 un = (u64)n, um = (u64)m;
    for (int t = 0; t < q; t++) {
        x = (100000005ULL * x + 20150823ULL) % (u64)MOD;
        u64 a = x / 100;
        x = (100000005ULL * x + 20150823ULL) % (u64)MOD;
        u64 b = x / 100;
        x = (100000005ULL * x + 20150823ULL) % (u64)MOD;
        u64 c = x / 100;
        int v = (int)(a % un) + 1;
        int u = (int)(b % um) + 1;
        int mod = nm1 - v - u + 1;          // >= 1
        int k = (int)(c % (u64)mod);        // 0 <= k < mod
        ops[(size_t)t] = v * W + u;
        kk[(size_t)t] = k;
        kcnt[k]++;
        if (k > maxk) maxk = k;
    }

    // 按 k 计数排序
    std::vector<int> start((size_t)maxk + 2, 0);
    {
        int s = 0;
        for (int k = 0; k <= maxk; k++) { start[k] = s; s += kcnt[k]; }
        start[maxk + 1] = s;
    }
    std::vector<int> bucket((size_t)q);
    {
        std::vector<int> pos(start.begin(), start.end());
        for (int t = 0; t < q; t++) bucket[(size_t)pos[kk[(size_t)t]]++] = ops[(size_t)t];
    }
    std::vector<int>().swap(ops);
    std::vector<int>().swap(kk);
    std::vector<int>().swap(kcnt);

    std::vector<int> M(NM, 0), S0(NM, 0), S1(NM, 0);
    int *So = S0.data(), *Sn = S1.data();

    for (int k = maxk; k >= 0; k--) {
        const int b0 = start[k], b1 = start[k + 1];
        for (int i = b0; i < b1; i++) M[(size_t)bucket[(size_t)i]]++;

        for (int r = 1; r <= n; r++) {
            const size_t base = (size_t)r * W;
            const size_t pb = base - W;
            // D 是固定算子，两个邻居都取旧数组 So（同一次扫描内不异步）
            for (int c = 1; c <= m; c++) {
                int val = So[pb + c] + So[base + c - 1];
                if (val >= MOD) val -= MOD;
                val += M[base + c];
                if (val >= MOD) val -= MOD;
                Sn[base + c] = val;
            }
        }
        for (int i = b0; i < b1; i++) M[(size_t)bucket[(size_t)i]] = 0;
        std::swap(So, Sn);
    }
    // 此时 So == H

    std::vector<int> F(NM, 0);
    for (int r = 1; r <= n; r++) {
        const size_t base = (size_t)r * W;
        const size_t pb = base - W;
        int left = 0;
        for (int c = 1; c <= m; c++) {
            int val = So[base + c] + F[pb + c];
            if (val >= MOD) val -= MOD;
            val += left;
            if (val >= MOD) val -= MOD;
            F[base + c] = val;
            left = val;
        }
    }

    // 输出
    {
        std::vector<char> buf;
        buf.reserve((size_t)n * (size_t)m * 4 + 16);
        char tmp[16];
        for (int r = 1; r <= n; r++) {
            const size_t base = (size_t)r * W;
            for (int c = 1; c <= m; c++) {
                int v = F[base + c];
                int len = 0;
                if (v == 0) tmp[len++] = '0';
                else { while (v) { tmp[len++] = (char)('0' + v % 10); v /= 10; } }
                while (len) buf.push_back(tmp[--len]);
                buf.push_back(c == m ? '\n' : ' ');
            }
        }
        fwrite(buf.data(), 1, buf.size(), stdout);
    }
    return 0;
}
