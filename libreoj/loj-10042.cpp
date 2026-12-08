// LibreOJ #10042 「一本通 2.1 练习 8」收集雪花
//
// 题意：给定 n 个（非负）整数，求最长的连续子段，使段内元素两两不同。
// 做法：滑动窗口 + 哈希表记每个值"上一次出现的位置"。
//   l 为窗口左端；扫到 a[r] 时，若它上次出现位置 p >= l，则 l 跳到 p + 1，
//   此时 [l, r] 无重复，用 r - l + 1 更新答案。均摊 O(n)（期望）。
//
// 输入：n <= 1e6，0 <= x_i <= 1e9；时限 1000 ms / 512 MB。
// 输出：一个整数，末尾不加换行——与 LibreOJ 样例输出字节一致；
//       LOJ 的 checker 为 lines 类型，对行尾换行不敏感，提交无碍。

#include <cstdio>
#include <cstring>
#include <vector>

namespace {

const int kBufSize = 1 << 16;

// 带缓冲的整数读入；返回 false 表示已到输入末尾。
class Reader {
public:
    Reader() : pos_(0), len_(0) {}

    bool readInt(int &out) {
        int c;
        do {
            if (pos_ == len_ && !refill()) return false;
            c = static_cast<unsigned char>(buf_[pos_++]);
        } while (c <= ' ');

        bool neg = false;
        if (c == '-') {
            neg = true;
            if (pos_ == len_ && !refill()) return false;
            c = static_cast<unsigned char>(buf_[pos_++]);
        }

        int v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            if (pos_ == len_ && !refill()) {
                out = neg ? -v : v;
                return true;
            }
            c = static_cast<unsigned char>(buf_[pos_++]);
        }
        out = neg ? -v : v;
        return true;
    }

private:
    bool refill() {
        len_ = static_cast<int>(fread(buf_, 1, kBufSize, stdin));
        pos_ = 0;
        return len_ > 0;
    }

    char buf_[kBufSize];
    int pos_;
    int len_;
};

// 开放寻址哈希表：键为原始数值，值为该值最近一次出现的下标。
// 槽位为空用 -1 标记（输入保证非负，故 -1 不会与真实键冲突）。
class LastPosTable {
public:
    explicit LastPosTable(int n) {
        unsigned cap = 1;
        while (cap < static_cast<unsigned>(n) * 2u) cap <<= 1;
        mask_ = cap - 1;
        keys_.resize(cap);
        last_.resize(cap);
        std::memset(&keys_[0], 0xFF, sizeof(int) * cap);
        std::memset(&last_[0], 0xFF, sizeof(int) * cap);
    }

    // 取得 key 对应的"上次出现下标"槽位（不存在则插入，值为 -1）。
    int &slot(int key) {
        unsigned h = static_cast<unsigned>(key);
        h *= 2654435761u;  // murmur3 收尾，打散低比特规律
        h ^= h >> 13;
        h *= 0x85ebca6bu;
        h ^= h >> 16;
        unsigned i = h & mask_;
        while (keys_[i] != -1 && keys_[i] != key) i = (i + 1) & mask_;
        if (keys_[i] == -1) keys_[i] = key;
        return last_[i];
    }

private:
    std::vector<int> keys_;
    std::vector<int> last_;
    unsigned mask_;
};

}  // namespace

int main() {
    Reader in;
    int n = 0;
    if (!in.readInt(n) || n <= 0) {
        std::fputs("0", stdout);
        return 0;
    }

    LastPosTable table(n);

    int ans = 0;
    int left = 0;
    for (int i = 0; i < n; ++i) {
        int x = 0;
        if (!in.readInt(x)) break;  // 实际数据比 n 短时按已读长度作答
        int &prev = table.slot(x);
        if (prev >= left) left = prev + 1;
        prev = i;
        if (i - left + 1 > ans) ans = i - left + 1;
    }

    std::printf("%d", ans);
    return 0;
}
