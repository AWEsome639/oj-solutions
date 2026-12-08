// LibreOJ #10034 「一本通 2.1 例 2」图书管理
// 操作：add s 加入书名 s；find s 查询 s 是否在馆（区分大小写）。
// n <= 30000，|s| <= 200。做法：输入整块读入 + 自定哈希 + 哈希表（零拷贝视图）。
// 输出与题面样例逐字节一致：答案行之间用 '\n' 分隔，末行后不再加换行。
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <unordered_set>

namespace {

// 指向输入缓冲区的视图：add 只记指针+长度，find 不必构造临时字符串。
struct View {
    const char* p;
    std::size_t n;
};

// FNV-1a 64 位 + splitmix64 收尾。不依赖 std::hash 的固定种子，
// 评测数据无法针对已知哈希构造退化；也不用多项式哈希，避免被卡。
struct ViewHash {
    std::size_t operator()(const View& v) const noexcept {
        std::uint64_t h = 1469598103934665603ULL;
        for (std::size_t i = 0; i < v.n; ++i) {
            h ^= static_cast<std::uint64_t>(static_cast<unsigned char>(v.p[i]));
            h *= 1099511628211ULL;
        }
        h ^= h >> 30;
        h *= 0xbf58476d1ce4e5b9ULL;
        h ^= h >> 27;
        h *= 0x94d049bb133111ebULL;
        h ^= h >> 31;
        return static_cast<std::size_t>(h);
    }
};

struct ViewEq {
    bool operator()(const View& a, const View& b) const noexcept {
        return a.n == b.n && (a.n == 0 || std::memcmp(a.p, b.p, a.n) == 0);
    }
};

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 一次读完全部输入；此后 buf 不再改动，View 指向它才是安全的。
    std::string buf;
    {
        char chunk[1 << 16];
        std::cin.read(chunk, sizeof(chunk));
        std::streamsize got = std::cin.gcount();
        while (got > 0) {
            buf.append(chunk, static_cast<std::size_t>(got));
            std::cin.read(chunk, sizeof(chunk));
            got = std::cin.gcount();
        }
    }
    if (buf.empty()) return 0;

    const char* const data = buf.data();
    const std::size_t size = buf.size();

    std::size_t pos = 0;
    while (pos < size && !(data[pos] >= '0' && data[pos] <= '9')) ++pos;
    long long n = 0;
    while (pos < size && data[pos] >= '0' && data[pos] <= '9') {
        n = n * 10 + (data[pos] - '0');
        ++pos;
    }
    while (pos < size && data[pos] != '\n') ++pos;  // 吃掉 n 所在行的行尾
    if (pos < size) ++pos;

    std::unordered_set<View, ViewHash, ViewEq> library;
    library.reserve(static_cast<std::size_t>(n) * 2 + 1);

    std::string out;
    out.reserve(static_cast<std::size_t>(n) * 4);
    bool first = true;

    for (long long i = 0; i < n && pos < size; ++i) {
        std::size_t e = pos;
        while (e < size && data[e] != '\n') ++e;
        std::size_t end = e;
        while (end > pos && data[end - 1] == '\r') --end;  // 兼容 CRLF 行尾

        std::size_t sep = pos;  // 指令与书名之间那一个空格
        while (sep < end && data[sep] != ' ') ++sep;

        if (sep < end) {
            const std::size_t clen = sep - pos;
            const char* const name = data + sep + 1;
            const std::size_t nlen = end - sep - 1;
            if (clen == 3 && std::memcmp(data + pos, "add", 3) == 0) {
                library.insert(View{name, nlen});
            } else if (clen == 4 && std::memcmp(data + pos, "find", 4) == 0) {
                const bool found = library.find(View{name, nlen}) != library.end();
                if (!first) out += '\n';
                out += found ? "yes" : "no";
                first = false;
            }
        }

        pos = (e < size) ? e + 1 : e;
    }

    std::cout.write(out.data(), static_cast<std::streamsize>(out.size()));
    return 0;
}
