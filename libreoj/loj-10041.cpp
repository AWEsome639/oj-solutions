// LOJ #10041 「一本通 2.1 练习 7」门票
//
// 题意：a_0 = 1，a_{i+1} = (A * a_i + (a_i mod B)) mod C，
//       求第一个"重复出现"的项的下标 i（a_0 记为下标 0），
//       若这样的 i 超过 2*10^6 则输出 -1。
//
// 做法：按定义顺推，用开放寻址哈希表记录已经出现过的值。
//       一旦某个值已经存在，它的下标就是答案；推满 2*10^6 步仍无重复则 -1。
//       时间 O(答案 + 2*10^6)，空间 O(表长)。
//
// 关键常量与安全性：
//   * A, B, C <= 10^9，故任意项 < C <= 10^9，unsigned 32 位足够，
//     且绝不等于空槽哨兵 0xFFFFFFFF（该值 > 4e9）。
//   * A * a_i <= 10^9 * (10^9-1) < 2^63，long long 乘法不溢出。
//   * 表长 2^22 = 4194304，容纳 2*10^6 + 1 个不同值时装填率约 0.477。

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {

const int kMaxIndex = 2000000;               // 题面给出的答案上限
const int kTableBits = 22;                   // 2^22 个槽位
const int kTableSize = 1 << kTableBits;
const std::uint32_t kEmpty = 0xFFFFFFFFu;    // 空槽哨兵（真实值 < 10^9）

// ⚠️ 必须显式 memset 成 0xFF：静态区默认零初始化，
// 而哨兵是 0xFFFFFFFF，若不清零会变成「所有槽位都非空且不等于待查值」，
// 线性探测永不终止（实测 3 秒未出结果）。
std::uint32_t g_table[kTableSize];

// 32 位整数混合，避免有规律的输入造成线性探测聚集。
inline std::uint32_t mix32(std::uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return x;
}

// 值 v 不在表中则插入并返回 true；已存在则返回 false。
inline bool insert_new(std::uint32_t v) {
    std::size_t pos = static_cast<std::size_t>(mix32(v) >> (32 - kTableBits));
    for (;;) {
        const std::uint32_t cur = g_table[pos];
        if (cur == kEmpty) {
            g_table[pos] = v;
            return true;
        }
        if (cur == v) return false;
        pos = (pos + 1) & static_cast<std::size_t>(kTableSize - 1);
    }
}

}  // namespace

int main() {
    long long A = 0, B = 0, C = 0;
    if (std::scanf("%lld %lld %lld", &A, &B, &C) != 3) return 0;

    // ⚠️ 哨兵是 0xFF 字节模式，必须显式填充；否则零初始化会让探测死循环。
    std::memset(g_table, 0xFF, sizeof(g_table));

    // 题面保证 C >= 1（C 是模数）。若 C <= 0 则数列无定义，防御性输出 -1，
    // 避免整除以 0 触发未定义行为。
    if (C <= 0) {
        std::printf("-1\n");
        return 0;
    }

    long long a = 1;                       // a_0 = 1，按题面不取模
    insert_new(static_cast<std::uint32_t>(a));

    const long long Arem = A % C;          // (A*a) mod C == ((A mod C)*a) mod C
    for (int i = 1; i <= kMaxIndex; ++i) {
        // 题面保证 B >= 1；B == 0 时 a mod B 无意义，防御性地取 0 而非崩溃。
        const long long add = (B > 0) ? (a % B) : 0;
        a = (Arem * a + add) % C;
        if (!insert_new(static_cast<std::uint32_t>(a))) {
            std::printf("%d\n", i);
            return 0;
        }
    }
    std::printf("-1\n");
    return 0;
}
