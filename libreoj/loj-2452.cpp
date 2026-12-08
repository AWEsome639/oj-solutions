// LOJ #2452 「POI2010」反对称 Antisymmetry
// 原请求 #10040 为壳题（正文指向本题且已关闭提交），故落盘真身号 2452。
//
// 题意：0/1 串（n <= 500000），统计「把 0/1 取反后再整串反转仍等于自身」的子串个数，
//       同一子串出现在不同位置分别计数。
//
// 关键观察：反对称子串长度必为偶数（奇数长度时中心字符须等于其自身取反，不可能）。
// 对偶数长度窗口 s[a..b]（b-a 为奇数，故 a+b 为奇数），条件 s[a+k] != s[b-k]。
// 令 c[i] = s[i] XOR (i & 1)。因 a+b 为奇数，(a+k) 与 (b-k) 奇偶性相反，于是
//   s[a+k] XOR ((a+k)&1) == s[b-k] XOR ((b-k)&1)
//   <=> s[a+k] == (1 XOR s[b-k])  <=> s[a+k] != s[b-k]。
// 即：s 的反对称子串 <-> c 的偶数长度回文子串（中心落在整数空隙 i-1|i 上，一一对应）。
// 长度 2k、中心 i 的回文 <=> 半径 k。故答案 = sum_i d2[i]，d2 为偶数回文半径（Manacher）。
//
// 复杂度 O(n) 时间；c 占 n 字节 + d2 占 4n 字节，n = 5e5 时约 2.5 MB，远低于 32 MB 限制。

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <string>
#include <iostream>

namespace loj2452 {

static const int MAXN = 500000;

static char cstr[MAXN + 1];   // c[i] = s[i] ^ (i & 1)，'0'/'1'
static int  d2[MAXN + 1];     // d2[i] = 中心在 i-1 与 i 之间的偶数回文个数（即最大半径）

}  // namespace loj2452

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);

    using namespace loj2452;

    int n = 0;
    if (!(std::cin >> n)) return 0;          // 空输入直接退出
    std::string s;
    std::cin >> s;

    // 显式校验，不做任何静默 clamp：题面保证 1 <= n <= 500000。
    if (n < 0 || n > MAXN) {
        std::fprintf(stderr, "n out of range: %d\n", n);
        return 2;
    }
    if ((int)s.size() != n) {
        std::fprintf(stderr, "length mismatch: n=%d len=%zu\n", n, s.size());
        return 1;
    }

    // 显式清零：静态数组虽然零初始化，但按约定不依赖隐式零值哨兵。
    std::memset(d2, 0, sizeof(d2));
    std::memset(cstr, 0, sizeof(cstr));

    for (int i = 0; i < n; ++i) {
        int bit = (s[i] - '0') ^ (i & 1);
        cstr[i] = (char)('0' + bit);
    }

    // Manacher（偶数长度版）：l, r 为当前最右回文覆盖区间 [l, r]（含端点）。
    long long answer = 0;
    int l = 0, r = -1;
    for (int i = 0; i < n; ++i) {
        int k = 0;
        if (i <= r) {
            int mirror = l + r - i + 1;   // i 关于中心 (l+r+1)/2 的镜像
            k = std::min(d2[mirror], r - i + 1);
        }
        while (i + k < n && i - k - 1 >= 0 && cstr[i + k] == cstr[i - k - 1]) {
            ++k;
        }
        d2[i] = k;
        answer += (long long)k;
        if (i + k - 1 > r) {
            l = i - k;
            r = i + k - 1;
        }
    }

    std::cout << answer << '\n';
    return 0;
}
