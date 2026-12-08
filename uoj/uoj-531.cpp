#include "lcs.h"

/* UOJ #531 【美团杯2020】最长公共子序列 —— 函数式（交互）题提交解
 * 形态：lcs.h + grader.cpp，只实现 find_permutation，本文件【不含 main】。
 *
 * 核心观察
 *   目标 p 是 1..n 的排列（每个值恰好出现一次）。对任意两个不同元素 x,y，
 *   令询问数组 A = [x, y]（len = 2），则
 *       LCS(A, p) = 2  <=>  pos_p(x) < pos_p(y)
 *   理由：p 中 x,y 各只出现一次，公共子序列 [x, y] 存在当且仅当 x 在 y 之前；
 *   长度只可能取 1 或 2，故这个 1 bit 就是一次"位置先后"比较。
 *   （反例提醒：A = [x, x] 的 LCS 恒为 1，重复元素不增加信息 —— 实测官方
 *     grader 返回 LCS([1,1]) = LCS([1,1,1]) = 1，故重复书写无用。）
 *
 * 做法
 *   一次询问 = 一次比较，于是对元素 1..n 做归并排序，按 pos_p 升序排出的序列
 *   就是 p 本身，直接写进 res。询问次数 = 归并排序的比较次数。
 *   最坏 C(n) = C(floor(n/2)) + C(ceil(n/2)) + n - 1：
 *   C(1..10) = 0,1,3,5,8,11,14,17,21,25，C(30) = 119，C(100) = 573 < 650（题面上限）。
 *   全排列穷举 n <= 9、爬山法 n = 30/100 都取到了上述上界，无一组超过 650。
 *
 * 兼容性
 *   不使用任何 STL（无 std:: 出现），不依赖任何隐式传递引入的头文件，
 *   Apple clang 与 UOJ 的 GCC 下 -std=c++98/11/14/17 -Wall -Wextra -pedantic 零告警。
 */

namespace { /* 内部链接：避免与评测库符号冲突 */

const int MAXN = 100;   /* 题面 Large Task: n <= 100 */

int val[MAXN];          /* 待排序元素，初值 1..n */
int buf[MAXN];          /* 归并缓冲 */
int qry[2];             /* 询问数组，len 恒为 2 */

/* 询问：pos_p(x) < pos_p(y) 是否成立 */
inline bool before(int x, int y)
{
    qry[0] = x;
    qry[1] = y;
    return get_lcs(2, qry) == 2;
}

void msort(int lo, int hi) /* 闭区间 [lo, hi] */
{
    if (lo >= hi) return;                  /* 必要：去掉后 n=1/2 段错误（实测 SIGSEGV） */
    int mid = lo + ((hi - lo) >> 1);
    msort(lo, mid);
    msort(mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (before(val[i], val[j])) buf[k++] = val[i++];
        else                        buf[k++] = val[j++];
    }
    while (i <= mid) buf[k++] = val[i++];   /* 必要：去掉后 p=[2,1] 输出 "2 0" */
    while (j <= hi)  buf[k++] = val[j++];
    for (int t = lo; t <= hi; ++t) val[t] = buf[t];
}

} /* namespace */

void find_permutation(int n, int res[])
{
    for (int i = 0; i < n; ++i) val[i] = i + 1;
    msort(0, n - 1);                        /* n == 0 时 lo=0 > hi=-1，安全返回 */
    for (int i = 0; i < n; ++i) res[i] = val[i];
}
