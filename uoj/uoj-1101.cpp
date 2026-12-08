// UOJ #1101 【UOJ Challenge #1】二维偏序
// 求 t_i = #{j < i : p_j < p_i}，输出 xor_i (i * t_i)
// 输入：1 字节 N(小端无需转换，M=2^N)，随后 4M 字节小端 uint32 排列
// 评测：wasm32 tick 计分，score = 1 - tick/1e10，>=0.5 即 AC
// 做法：从左到右扫描，用（1-based）Fenwick 树维护已出现值的计数，
//       prefix(v) 即 t_i；O(M log M)。
#include <unistd.h>
#include <cstdint>
#include <cstdio>

static const uint32_t MAXM = (1u << 24) + 1;

static uint32_t p[1u << 24];
static uint32_t bit[MAXM];

int main() {
    unsigned char lg = 0;
    if (read(0, &lg, 1) != 1) return 1;
    const uint32_t n = 1u << lg;

    char *ptr = reinterpret_cast<char *>(p);
    size_t len = static_cast<size_t>(n) * 4;
    while (len > 0) {
        ssize_t got = read(0, ptr, len);
        if (got <= 0) break;
        ptr += got;
        len -= static_cast<size_t>(got);
    }

    uint64_t ans = 0;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t v = p[i];
        uint32_t x = v, s = 0;
        while (x) {              // prefix sum over indices 1..v  ==  #{已出现且 < v}
            s += bit[x];
            x &= x - 1;
        }
        ans ^= static_cast<uint64_t>(i) * s;
        for (uint32_t y = v + 1; y <= n; y += y & (0u - y)) ++bit[y];
    }

    printf("%llu\n", static_cast<unsigned long long>(ans));
    return 0;
}
