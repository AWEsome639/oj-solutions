// UOJ #1108 【UOJ Challenge #1】三维偏序
// 标准 IO（二进制输入），必须有 main。
// 输入：1 字节 N，然后 4M 字节 p（小端 u32），然后 4M 字节 q（小端 u32），M=2^N。
// 输出：一行十进制整数 = XOR_{i=0}^{M-1} (i * t_i)，t_i = #{j<i : p_j<p_i 且 q_j<q_i}
//
// 做法：CDQ 分治（对「时间下标」分治；每层把两半各自按 p 归并有序，
//       扫右半时把 p 更小的左半点插入 Fenwick(q)，查 q 前缀）=> O(M log^2 M)。
// 关键：分治轴是时间下标；p 序只是每层归并的副产品。段内 BIT 用完必须回滚，
//       因为同一层的所有段共用同一个 BIT。
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>

static uint32_t *bit;   // Fenwick over q, 1-indexed, size M+1
static uint32_t BITN;

static inline void bit_add(uint32_t i) {
    // i is already q+1
    for (; i <= BITN; i += i & (0u - i)) bit[i]++;
}
static inline void bit_sub(uint32_t i) {
    for (; i <= BITN; i += i & (0u - i)) bit[i]--;
}
static inline uint32_t bit_sum(uint32_t i) {
    uint32_t s = 0;
    for (; i; i &= i - 1) s += bit[i];
    return s;
}

int main() {
    // ---- read binary input: 1 byte N, then 4M bytes p, then 4M bytes q (all little-endian) ----
    unsigned char nb;
    if (fread(&nb, 1, 1, stdin) != 1) return 0;
    uint32_t N = nb;
    if (N < 1 || N > 24) return 0;          // 题面数据范围 1 <= N <= 24
    uint32_t M = 1u << N;
    size_t sz = sizeof(uint32_t) * (size_t)M;
    uint32_t *p = (uint32_t *)malloc(sz);
    uint32_t *q = (uint32_t *)malloc(sz);
    if (!p || !q) return 1;
    if (fread(p, 1, sz, stdin) != sz) return 0;   // host 是小端，直接按 u32 读入即小端语义
    if (fread(q, 1, sz, stdin) != sz) return 0;

    // ---- CDQ working arrays ----
    uint32_t *id = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)M);
    uint32_t *tmp = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)M);
    uint32_t *t = (uint32_t *)calloc((size_t)M, sizeof(uint32_t));
    bit = (uint32_t *)calloc((size_t)M + 1, sizeof(uint32_t));
    BITN = M;
    if (!id || !tmp || !t || !bit) return 1;
    // CDQ 的下标轴必须是「时间」(原始位置 0..M-1)；p 序由每层归并得到
    for (uint32_t i = 0; i < M; i++) id[i] = i;

    // ---- CDQ bottom-up: merge by p, Fenwick over q ----
    for (uint32_t half = 1; half < M; half <<= 1) {
        uint32_t step = half << 1;
        for (uint32_t l = 0; l < M; l += step) {
            uint32_t mid = l + half;
            uint32_t r = l + step;
            if (mid > M) mid = M;
            if (r > M) r = M;
            // sweep right half in increasing p, insert left-half points with smaller p
            uint32_t j = l;
            for (uint32_t i = mid; i < r; i++) {
                uint32_t idr = id[i];
                uint32_t pr = p[idr];
                while (j < mid && p[id[j]] < pr) {
                    bit_add(q[id[j]] + 1);
                    j++;
                }
                t[idr] += bit_sum(q[idr]);
            }
            // rollback: BIT is shared by all segments of this level and must be empty again
            for (uint32_t a = l; a < j; a++) bit_sub(q[id[a]] + 1);
            // merge two p-sorted halves
            uint32_t a = l, b = mid, k = l;
            while (a < mid && b < r) {
                if (p[id[a]] <= p[id[b]]) tmp[k++] = id[a++];
                else                     tmp[k++] = id[b++];
            }
            while (a < mid) tmp[k++] = id[a++];
            while (b < r)   tmp[k++] = id[b++];
            memcpy(id + l, tmp + l, sizeof(uint32_t) * (size_t)(r - l));
        }
    }

    // ---- answer ----
    uint64_t ans = 0;
    for (uint32_t i = 0; i < M; i++) ans ^= (uint64_t)i * (uint64_t)t[i];
    printf("%llu\n", (unsigned long long)ans);
    return 0;
}
