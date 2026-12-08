// LOJ #10035 「一本通 2.1 练习 1」Power Strings  (原题: POJ 2406)
//
// 题意: 若干行输入, 每行一个长度 <= 1e6 的字符串, 单独一行的 "." 表示结束;
//       对每个串求: 它最多能由多少个完全相同的子串首尾相接组成 (即最小循环节的重复次数).
//       例: "ababab" -> 3, "abcd" -> 1, "aaaa" -> 4.
//
// 做法: KMP 前缀函数 (失配数组) 求最小周期.
//       记 n = |S|, p = n - f[n-1] (f 为以各位置结尾的最长 border 长度).
//       若 p 整除 n, 则最小循环节就是 p, 答案为 n / p; 否则 S 不是周期串, 答案为 1.
//       正确性: p 是 S 的周期 <=> n - f[n-1] 是周期, 且它是 S 的最小周期;
//       当且仅当 p | n 时该周期能整分 S.
//
// 复杂度: 每个串 O(n) 时间, O(n) 空间 (f 复用, 峰值约 4 * 1e6 字节).
//
// 编译: g++ -O2 -std=c++14 -Wall -Wextra -pedantic
//
// 输出格式: 每个答案占一行, 最后一个答案后不补换行 (行式 checker 按行比较, 与题面样例
//           的字节表示一致: 样例输出为 "1\n4\n3").

#include <cstddef>
#include <cstdio>
#include <string>
#include <vector>

namespace {

const std::size_t kReadChunk = 1u << 20;   // 1 MiB 输入缓冲
const std::size_t kFlushSize = 1u << 20;   // 1 MiB 输出缓冲阈值

char g_inbuf[kReadChunk];

// 逐字节读入: 避免 std::cin / scanf 在高总输入量下的格式化开销.
class FastInput {
public:
    FastInput() : len_(0), pos_(0) {}

    // 返回下一个字节 (0..255); 流结束返回 -1.
    int nextByte() {
        if (pos_ == len_) {
            len_ = std::fread(g_inbuf, 1, kReadChunk, stdin);
            pos_ = 0;
            if (len_ == 0) return -1;
        }
        return static_cast<unsigned char>(g_inbuf[pos_++]);
    }

    // 读一行, 去掉行尾的 '\n' (同时容忍 CRLF 里的 '\r').
    // 若已经在流尾且没有读到任何字节, 返回 false.
    bool readLine(std::string &dst) {
        dst.clear();
        int c = nextByte();
        if (c < 0) return false;
        while (c >= 0 && c != '\n') {
            if (c != '\r') dst.push_back(static_cast<char>(c));
            c = nextByte();
        }
        return true;
    }

private:
    std::size_t len_;
    std::size_t pos_;
};

// 把正整数以十进制逐位追加到 out (不写符号/空白).
void appendInt(std::string &out, int value) {
    char digits[16];
    int used = 0;
    if (value <= 0) {
        out.push_back('0');
        return;
    }
    while (value > 0) {
        digits[used++] = static_cast<char>('0' + value % 10);
        value /= 10;
    }
    while (used > 0) out.push_back(digits[--used]);
}

// 返回 S 的最小循环节的重复次数 (不是周期串则返回 1).
int periodCount(const std::string &s, std::vector<int> &fail) {
    const int n = static_cast<int>(s.size());
    fail.resize(static_cast<std::size_t>(n));

    fail[0] = 0;
    for (int i = 1; i < n; ++i) {
        int j = fail[i - 1];
        while (j > 0 && s[i] != s[j]) j = fail[j - 1];
        if (s[i] == s[j]) ++j;
        fail[i] = j;
    }

    const int p = n - fail[n - 1];   // 最小周期长度, 恒 >= 1
    if (n % p == 0) return n / p;
    return 1;
}

}  // namespace

int main() {
    FastInput in;
    std::string line;
    std::string out;
    std::vector<int> fail;

    out.reserve(kFlushSize + 32);

    bool first = true;
    while (in.readLine(line)) {
        if (line == ".") break;          // 结束标记
        if (line.empty()) continue;      // 空行不是合法用例, 跳过以免 n = 0 取模
        if (!first) out.push_back('\n');
        appendInt(out, periodCount(line, fail));
        first = false;
        if (out.size() >= kFlushSize) {
            std::fwrite(out.data(), 1, out.size(), stdout);
            out.clear();
        }
    }
    if (!out.empty()) std::fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
