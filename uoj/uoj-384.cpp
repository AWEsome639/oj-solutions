// UOJ #384 【HNOI2018】寻宝游戏
// 标准 IO（附件仅样例数据，无 .h/grader.cpp），必须有 main。
// 做法：逐位独立刻画运算符串 s。设 s_i=1 表示 OR、0 表示 AND。
//   对某一位列 j，值位 = 「最靠右的满足 s_i = b_i 的下标 i」处的 b_i（全不匹配则为 0）。
//   等价于：r_j = 1  <=>  R >= 2^n - B_j ，其中 R = Σ s_i 2^(i-1)，B_j = Σ b_i 2^(i-1)。
//   于是多列条件取交 => R ∈ [max_{r_j=1}(2^n-B_j), min_{r_j=0}(2^n-B_j-1)]，区间长度
//   ans = min_{r_j=1} B_j - max_{r_j=0} B_j （<=0 则 0）。
//   哨兵：无 r_j=1 时 minB1 = 2^n；无 r_j=0 时 maxB0 = 0。
// 实现：把每列按 B 的大小排序（B 是 n 位二进制数，用等长字符串比较）；查询走一遍有序表取两端。
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>

typedef long long ll;

namespace {

const ll MOD = 1000000007LL;

// ---------- 快速读入 -------------
struct FastIn {
    std::vector<char> buf;
    size_t pos;
    explicit FastIn(bool dummy) : pos(0) {
        (void)dummy;
        size_t cap = 1u << 22, len = 0;
        buf.resize(cap);
        for (;;) {
            if (len == buf.size()) buf.resize(buf.size() * 2);
            size_t got = fread(buf.data() + len, 1, buf.size() - len, stdin);
            if (got == 0) break;
            len += got;
        }
        buf.resize(len + 1);
        buf[len] = '\0';
    }
    int nextInt() {
        while (buf[pos] && (buf[pos] < '0' || buf[pos] > '9')) ++pos;
        int x = 0;
        while (buf[pos] >= '0' && buf[pos] <= '9') { x = x * 10 + (buf[pos] - '0'); ++pos; }
        return x;
    }
    // 读一个非空白 token，写入 out（调用方保证空间足够），返回长度
    int nextToken(char *out) {
        while (buf[pos] && (unsigned char)buf[pos] <= ' ') ++pos;
        int len = 0;
        while (buf[pos] && (unsigned char)buf[pos] > ' ') { out[len++] = buf[pos++]; }
        return len;
    }
};

ll modPow(ll base, ll e) {
    ll r = 1 % MOD;
    base %= MOD;
    while (e > 0) {
        if (e & 1) r = r * base % MOD;
        base = base * base % MOD;
        e >>= 1;
    }
    return r;
}

}  // namespace

int main() {
    FastIn in(true);

    const int n = in.nextInt();
    const int m = in.nextInt();
    const int q = in.nextInt();
    if (n <= 0 || m <= 0) return 0;

    // rows: 扁平存放 n 行、每行 m 个 '0'/'1'（含分别用 char）
    std::vector<char> rows((size_t)n * (size_t)m);
    {
        std::vector<char> tmp((size_t)m + 8);
        for (int i = 0; i < n; ++i) {
            in.nextToken(tmp.data());
            memcpy(rows.data() + (size_t)i * (size_t)m, tmp.data(), (size_t)m);
        }
    }

    // pow2[i] = 2^i mod MOD
    std::vector<ll> pow2((size_t)n + 1);
    pow2[0] = 1;
    for (int i = 1; i <= n; ++i) pow2[i] = pow2[i - 1] * 2 % MOD;

    // 每列：等长字符串（最高位先），写成 colStr[j][k] 对应 i = n-k 的位（权重 2^(n-k-1)）
    //       即字符串第 0 位是 i=n 的位（最高位），保证字典序 == 数值序。
    std::vector<std::string> colStr((size_t)m);
    std::vector<ll> colMod((size_t)m, 0);
    for (int j = 0; j < m; ++j) colStr[j].resize((size_t)n);
    for (int i = 0; i < n; ++i) {
        const char *row = rows.data() + (size_t)i * (size_t)m;
        const int k = n - 1 - i;                 // 字符串位置
        const ll w = pow2[(size_t)i];            // 权重 2^i
        // 该列的位是 rows[i*m + j]，cols 存储方向：j 为列索引
        // 注意 colStr[j] 的第 k 个字符 = a_i 的第 j 位
        for (int j = 0; j < m; ++j) {
            char c = row[j];
            colStr[j][(size_t)k] = c;
            if (c == '1') {
                colMod[j] += w;
                if (colMod[j] >= MOD) colMod[j] -= MOD;
            }
        }
    }

    // 按 B 升序排列表
    std::vector<int> ord((size_t)m);
    for (int j = 0; j < m; ++j) ord[(size_t)j] = j;
    std::sort(ord.begin(), ord.end(), [&colStr](int a, int b) {
        return colStr[(size_t)a] < colStr[(size_t)b];
    });

    const ll powN = modPow(2, n);  // 2^n mod MOD（哨兵 minB1 = 2^n）
    std::vector<char> rbuf((size_t)m + 8);

    // 输出缓冲
    std::vector<char> out;
    out.reserve((size_t)q * 12 + 16);

    for (int qi = 0; qi < q; ++qi) {
        int len = in.nextToken(rbuf.data());
        if (len < m) {  // 理论上不会发生；防御性补齐
            memset(rbuf.data() + len, '0', (size_t)(m - len));
        }
        // maxB0: 降序第一个 r_j=0（B 最大者）
        int c0 = -1;
        for (int t = m - 1; t >= 0; --t) {
            int j = ord[(size_t)t];
            if (rbuf[(size_t)j] != '1') { c0 = j; break; }
        }
        // minB1: 升序第一个 r_j=1（B 最小者）
        int c1 = -1;
        for (int t = 0; t < m; ++t) {
            int j = ord[(size_t)t];
            if (rbuf[(size_t)j] == '1') { c1 = j; break; }
        }

        ll ansMod;
        if (c1 < 0) {
            // 没有要求为 1 的列：ans = 2^n - B_{c0}（c0 必存在，m>=1 且 r 全 0）
            ll b0 = (c0 >= 0) ? colMod[(size_t)c0] : 0;
            ansMod = (powN - b0 % MOD + MOD) % MOD;
        } else if (c0 < 0) {
            // 没有要求为 0 的列：ans = B_{c1}
            ansMod = colMod[(size_t)c1];
        } else {
            // 精确比较两列的 B（等长字符串字典序即数值序）：B_{c1} > B_{c0} 才有正长度
            bool positive = colStr[(size_t)c1] > colStr[(size_t)c0];
            if (!positive) {
                ansMod = 0;
            } else {
                ansMod = (colMod[(size_t)c1] - colMod[(size_t)c0] + MOD) % MOD;
            }
        }

        char num[16];
        int t = 0;
        if (ansMod == 0) { num[t++] = '0'; }
        else {
            char rev[16]; int rl = 0; ll v = ansMod;
            while (v > 0) { rev[rl++] = (char)('0' + (int)(v % 10)); v /= 10; }
            for (int k = rl - 1; k >= 0; --k) num[t++] = rev[k];
        }
        num[t++] = '\n';
        out.insert(out.end(), num, num + t);
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
