// UOJ #143 【UER #5】万圣节的数列
// 结论：长度 <= 2 的子序列必然全是等差子序列，值相同的 k 个元素必贡献 C(k,3) 个；
// 其余（三个值互不相同的）等差三元组可以被完全避免，因此最小值 =
//     n + C(n,2) + sum_v C(cnt[v],3)
// 构造：把元素按「值的二进制位反转」排序。证明：设三元组 x+z=2y（三值互异），
// 令 j = v2(|y-x|)，则三者低 j 位全相同、第 j 位上 x 与 z 相同而 y 相反，
// 故按位反转比较时 y 与 x、y 与 z 的第一次差异都发生在第 j 位，
// 于是 y 严格大于两者或严格小于两者 —— 永远不在另外两者"之间"，不成等差子序列。
// 值相同的一批元素位反转相同、在序列中连续成块，同理整块落在另一侧。
#include <algorithm>
#include <cstdio>
#include <vector>

typedef unsigned int u32;
typedef unsigned long long u64;

static u32 rev32(u32 x) {
    u32 r = 0;
    for (int i = 0; i < 32; ++i) {
        r = (r << 1) | (x & 1u);
        x >>= 1;
    }
    return r;
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<u32> a(n);
    for (int i = 0; i < n; ++i) {
        u64 t = 0;
        if (scanf("%llu", &t) != 1) t = 0;
        a[i] = (u32)t;
    }
    std::vector<int> id(n);
    for (int i = 0; i < n; ++i) id[i] = i;
    std::vector<u64> key(n);
    for (int i = 0; i < n; ++i) key[i] = (u64)rev32(a[i]);
    std::sort(id.begin(), id.end(), [&](int p, int q) {
        if (key[p] != key[q]) return key[p] < key[q];
        return p < q;
    });
    for (int i = 0; i < n; ++i) {
        printf("%d%c", id[i] + 1, i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
