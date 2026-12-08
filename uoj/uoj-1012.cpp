/* stack = 128 */
// UOJ #1012  Permutation — 函数式提交（只实现 perm_work，不含 main）
// ⚠️ 本题评测用 -nostdinc -ffreestanding：禁止任何 <...> 标准头，也不要跑 prep.sh（会插 20 个标准头导致 CE）
// 模型：给定置换 p（通过 perm_get/perm_set 交互），就地把它改成 p 的逆。
// 做法：每个环在「最小元素」处就地翻转一次（反转一个环恰好等于取该环上的逆）。
//      扫 x=1..n：若 x 所在环所有元素都 >= x（即 x 是该环最小值）就翻转它，
//      否则说明该环早先已在其最小值处翻转过 —— 直接跳过。
// 内存：只用 4 个局部变量，无全局量；静态区 = 240 - S。
// 时间：翻转 O(n) 总计；判定走查最坏 Theta(n^2)（见 uoj-1012.md），随机数据 O(n log n)。
#include "perm.h"

void perm_work(int n) {
    int i, j, v, nv;
    for (i = 1; i <= n; ++i) {
        v = perm_get(i);
        if (v == i) continue;                 /* 不动点，自身就是逆 */
        j = v;
        while (j != i && j > i) j = perm_get(j);  /* 回到 i => i 是环最小值；遇 j<i => 已处理 */
        if (j != i) continue;
        j = i;                                /* 就地反转环：q[c_t] = c_{t-1} */
        while (v != i) {
            nv = perm_get(v);
            perm_set(v, j);
            j = v;
            v = nv;
        }
        perm_set(i, j);
    }
}
