// UOJ #914 【CSP-S 2024】决斗
// 结论: 答案 = n - 最大匹配数。
// 匹配: 一只怪(攻击力 r)可击杀另一只 r 严格更小的怪; 每个怪至多攻击一次, 故击杀关系
// 是一个"击杀者互不相同、被杀者互不相同"的二分匹配, 边条件 r_killer > r_victim。
// 该结构是链图, 排序后双指针贪心即得最大匹配: 从小到大枚举"被杀者", 用最小的、
// 严格大于它的可用怪去杀。
// 可构造性: 击杀关系沿 r 严格递减, 无环, 按"先杀后被杀"拓扑序执行即可; 未被用作击杀者
// 的存活怪可在开局对任意另一只怪做一次"无效攻击"(r <= 防御) 以满足"存活者都攻击过"。
// 唯一的强制项: 严格最大值怪永远不死, 它必须当击杀者(若 1<n 且匹配非空) —— 双指针在
// n>=2 且存在可匹配对时必然用到最大元素, 故与上式一致。n=1 时输出 1。
#include <cstdio>
#include <algorithm>
#include <vector>

int main() {
    int n;
    if (std::scanf("%d", &n) != 1) return 0;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        if (std::scanf("%d", &a[i]) != 1) a[i] = 0;
    }
    std::sort(a.begin(), a.end());

    int matches = 0;
    int i = 0;                 // 待击杀(最小)的怪
    int j = 1;                 // 候选击杀者
    while (i < n && j < n) {
        if (a[j] > a[i]) {     // j 能杀掉 i
            ++matches;
            ++i;
            ++j;
        } else {               // a[j] <= a[i]: j 连当前最小的都杀不了, 更杀不了后面的
            ++j;
        }
    }

    std::printf("%d\n", n - matches);
    return 0;
}
