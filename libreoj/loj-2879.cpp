// LOJ 2879 「JOISC 2014 Day3」JOIOJI
// 求最长的连续子串, 使 J/O/I 出现次数相同.
// 前缀和: 子串 (i,j] 合法  <=>  cJ(j)-cJ(i) = cO(j)-cO(i) = cI(j)-cI(i)
//         等价于二元组 (cJ-cO, cJ-cI) 在 i 与 j 处相同
// 扫一遍, 哈希表记录每个二元组最早出现的位置, O(N)
#include <cstdio>
#include <unordered_map>

const int MAXN = 200005;
char s[MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (scanf("%s", s) != 1) return 0;
    std::unordered_map<long long, int> first;
    first.reserve(1 << 18);
    first.max_load_factor(0.7f);
    const long long B = 400003;  // > 2N, 保证 (dj*B+di) 单射
    first[0] = 0;                // 空前缀: dj=di=0
    long long cJ = 0, cO = 0, cI = 0;
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        char c = s[i - 1];
        if (c == 'J') ++cJ; else if (c == 'O') ++cO; else ++cI;
        long long key = (cJ - cO) * B + (cJ - cI);
        auto it = first.find(key);
        if (it == first.end()) {
            first.emplace(key, i);
        } else {
            int len = i - it->second;
            if (len > ans) ans = len;
        }
    }
    printf("%d\n", ans);
    return 0;
}
