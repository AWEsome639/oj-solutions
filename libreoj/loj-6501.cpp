// LOJ #6501 「雅礼集训 2018 Day4」Cube
//
// 题意：n 维基础图形（n 维超立方体）中有多少个 m 维基础图形（m <= n），
//       多组询问，答案对 998244353 取模。
//
// 计数：一个 m 维面由「选定 m 个自由坐标 + 其余 n-m 个坐标各固定 0/1」决定，
//       故 f(n,m) = C(n,m) * 2^(n-m)。
//       验证：n=3 时 8, 12, 6, 1 —— 即点、棱、面、体，与题面样例一致。
//
// 做法：预处理阶乘、阶乘逆元、2 的幂（线性），每组询问 O(1)。
//       复杂度 O(maxn + T)，maxn <= 1e5。

#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {

const long long MOD = 998244353;

// 快速幂：指数用 long long，避免 int 右移的未定义行为
long long mod_pow(long long base, long long exp) {
    base %= MOD;
    if (base < 0) base += MOD;
    long long result = 1;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

class FastInput {
public:
    FastInput() : pos_(0), len_(0) {}

    // 返回 false 表示读到文件末尾
    bool readInt(int &out) {
        int c = getChar();
        if (c < 0) return false;
        while (c >= 0 && (c < '0' || c > '9') && c != '-') c = getChar();
        if (c < 0) return false;
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = getChar();
        }
        long long value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = getChar();
        }
        out = static_cast<int>(neg ? -value : value);
        return true;
    }

private:
    int getChar() {
        if (pos_ == len_) {
            len_ = static_cast<int>(fread(buf_, 1, sizeof(buf_), stdin));
            pos_ = 0;
            if (len_ == 0) return -1;
        }
        return buf_[pos_++];
    }

    char buf_[1 << 16];
    int pos_;
    int len_;
};

}  // namespace

int main() {
    FastInput in;
    int t = 0;
    if (!in.readInt(t)) {
        // 空输入：不输出任何内容
        return 0;
    }
    if (t < 0) t = 0;

    std::vector<int> qn(static_cast<size_t>(t)), qm(static_cast<size_t>(t));
    int max_n = 0;
    for (int i = 0; i < t; ++i) {
        int n = 0, m = 0;
        if (!in.readInt(n)) {  // 输入不足时按已读到的组数截断，避免越界
            qn.resize(static_cast<size_t>(i));
            qm.resize(static_cast<size_t>(i));
            t = i;
            break;
        }
        in.readInt(m);
        // 题面保证 0 <= m <= n，这里做防御性收敛，绝不越界访问
        if (n < 0) n = 0;
        if (m < 0) m = 0;
        if (m > n) m = n;
        qn[static_cast<size_t>(i)] = n;
        qm[static_cast<size_t>(i)] = m;
        if (n > max_n) max_n = n;
    }

    // 阶乘、阶乘逆元、2 的幂
    const size_t size = static_cast<size_t>(max_n) + 1;
    std::vector<long long> fact(size, 1), inv_fact(size, 1), pow2(size, 1);
    for (int i = 1; i <= max_n; ++i) {
        fact[static_cast<size_t>(i)] = fact[static_cast<size_t>(i - 1)] * i % MOD;
    }
    inv_fact[static_cast<size_t>(max_n)] = mod_pow(fact[static_cast<size_t>(max_n)], MOD - 2);
    for (int i = max_n; i > 0; --i) {
        inv_fact[static_cast<size_t>(i - 1)] =
            inv_fact[static_cast<size_t>(i)] * i % MOD;
    }
    for (int i = 1; i <= max_n; ++i) {
        pow2[static_cast<size_t>(i)] = pow2[static_cast<size_t>(i - 1)] * 2 % MOD;
    }

    // 输出缓冲
    std::vector<char> out;
    out.reserve(static_cast<size_t>(t) * 12 + 16);

    for (int i = 0; i < t; ++i) {
        if (i > 0) out.push_back('\n');  // 行间换行，末行不加换行（与题面样例字节一致）
        const int n = qn[static_cast<size_t>(i)];
        const int m = qm[static_cast<size_t>(i)];
        // f(n,m) = C(n,m) * 2^(n-m)
        long long comb = fact[static_cast<size_t>(n)];
        comb = comb * inv_fact[static_cast<size_t>(m)] % MOD;
        comb = comb * inv_fact[static_cast<size_t>(n - m)] % MOD;
        long long ans = comb * pow2[static_cast<size_t>(n - m)] % MOD;

        char digits[16];
        int len = 0;
        if (ans == 0) {
            digits[len++] = '0';
        } else {
            while (ans > 0) {
                digits[len++] = static_cast<char>('0' + static_cast<int>(ans % 10));
                ans /= 10;
            }
        }
        while (len > 0) out.push_back(digits[--len]);
    }

    if (!out.empty()) {
        fwrite(&out[0], 1, out.size(), stdout);
    }
    return 0;
}
