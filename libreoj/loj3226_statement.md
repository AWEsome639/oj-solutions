# LOJ #3226（api id 3226，displayId 3226）「USACO 2019.12 Platinum」Greedy Pie Eaters

> 题面来源：`POST https://api.loj.ac/api/problem/getProblem`
> `{"id":3226,"localizedContentsOfLocale":"zh_CN","samples":true,"tagsOfLocale":"zh_CN","judgeInfo":true}`
> 2026-12-07 抓取，按 API 原文完整保留（含 `$...$` 数学式）。
> 原始 JSON：`work/easy/loj3226_statement.raw.json`。
>
> 编号核对：`meta.id = 3226`，`meta.displayId = 3226`（二者相同；`loj_displayid_to_apiid.json`
> 中 3226 -> 3226 一致）。displayId 与 api id 相同，所以文件名 `loj-3226.cpp` 无歧义。
>
> 统计：提交 **429** / 通过 **187**，AC 率 **43.59%**（sub >= 250，非小样本噪声；来源
> `loj_problems_index.json` 与 `loj_remaining.json`，2026-12-07 20:20 的索引）。
>
> 标签：区间 DP、USACO Contest、2019。
>
> 判题信息（`judgeInfo`）：`type = Traditional`（非提交答案、非交互）；
> `timeLimit = 1000 ms`；`memoryLimit = 256 MiB`；`runSamples = true`；
> `checker = {"type": "lines", "caseSensitive": true}`（lines，逐行比对、区分大小写）；
> `subtasks = null`（子任务只写在题面文字里）；`isPublic = true`、`submittable = true`。
> 官方样例：**1 组**（见下）。
>
> 账号核对：`querySubmission({problemId:3226, submitter:"Andrew_Oscar"})` ->
> `{"submissions":[], ...}`，从未提交过；`loj_ac_api_ids.txt`（765 个 AC 的 api id）里也没有 3226。
>
> 原题：USACO 2019 December Contest, Platinum, Problem 1
> <http://usaco.org/index.php?page=viewproblem2&cpid=972>。

## 题目描述

**题目译自 [USACO 2019 December Contest, Platinum](http://usaco.org/index.php?page=dec19results) Problem 1. [Greedy Pie Eaters](http://usaco.org/index.php?page=viewproblem2&cpid=972)**

Farmer John 有 $M$ 头奶牛，为了方便，编号为 $1\ldots M$。这些奶牛平时都吃青草，但是喜欢偶尔换换口味。Farmer John 一天烤了 $N$ 个派请奶牛吃，这 $N$ 个派编号为 $1\ldots N$。第 $i$ 头奶牛喜欢吃编号在 $[l_i,r_i]$ 中的派（包括两端），并且没有两头奶牛喜欢吃相同范围的派。第 $i$ 头奶牛有一个体重 $w_i$，这是一个在 $[1, 10^6]$ 中的正整数。

Farmer John 可以选择一个奶牛序列 $c_1,c_2,\ldots c_K$，并让这些奶牛按这个顺序轮流吃派。不幸的是，这些奶牛不知道分享！当奶牛 $c_i$ 吃派时，她会把她喜欢吃的派都吃掉——也就是说，她会吃掉编号在 $[l_{c_i},r_{c_i}]$ 中所有剩余的派。Farmer John 想要避免当轮到一头奶牛吃派时，她所有喜欢的派在之前都被吃掉了这样尴尬的情况。因此，他想让你计算，要使奶牛按 $c_1,c_2,\ldots c_K$ 的顺序吃派，轮到这头奶牛时她喜欢的派至少剩余一个的情况下，这些奶牛的最大可能体重（$w_{c_1}+w_{c_2}+\ldots +w_{c_K}$）是多少。

## 输入格式

第一行包含两个正整数 $N,M$；

接下来 $M$ 行，每行三个正整数 $w_i,l_i,r_i$。

## 输出格式

输出对于一个合法的序列，最大可能的体重值。

## 样例

### 样例 1 输入

```
2 2
100 1 2
100 1 1
```

### 样例 1 输出

```
200
```

### 样例解释

在这个样例中，如果奶牛 $1$ 先吃，那么奶牛 $2$ 就吃不到派了。然而，先让奶牛 $2$ 吃，然后奶牛 $1$ 只吃编号为 $2$ 的派，仍可以满足条件。

## 数据范围与提示

对于全部数据，$1\le N\le 300,1\le M\le \frac{N(N-1)}{2},1\le l_i\le r_i\le N,1\le w_i\le 10^6$。

对于测试点 $2\sim 5$，满足 $N\le 50,M\le 20$；

对于测试点 $6\sim 9$，满足 $N\le 50$。

## 子任务覆盖表（本解法 O(N^3) 全档覆盖）

| 档位 | 题面约束 | 解法覆盖 | 证据 |
|---|---|---|---|
| 测试点 1（题面未单列，最小档） | N >= 1, M >= 1 | 同一 O(N^3)；N=1/2 全枚举 | G6：N=1、N=2 的全部奶牛子集（含空集）逐一核对 |
| 测试点 2~5 | N <= 50，M <= 20 | 同一 O(N^3)，<= 1.25e5 单元 | G1/G2/G3/G5 随机 + 结构用例，对拍 0 差异 |
| 测试点 6~9 | N <= 50 | 同上 | 同上 |
| 测试点 10（100%） | N <= 300，M <= N(N-1)/2 = 44850，w <= 1e6 | O(N^3) = 4.5e6 单元，18.2 MB | 满规模 N=300/M=44850 实测 0.018 s、21.3 MB，ASan+UBSan 干净 |

端点/闭合公式核对（详见 `work/easy/loj-3226.selfcheck.md`）：

| 边界 | 结果 |
|---|---|
| N = 1 | `1 1 / 5 1 1` -> 5；`1 0`（无奶牛，题面外）-> 0 |
| N = 2 全部 4 种奶牛子集 | 与精确 oracle 一致（含官方样例 -> 200） |
| 闭合公式：所有区间（含单点）权重 1 | 答案恰为 N；N=1..8 逐点命中 |
| M 取题面上界 | N=300、M=44850 两套满规模 -> 295732427 / 296938824，均 <= N*maxw = 3e8 |
| 权重上界 1e6 | 见上；`long long` 累加，无 clamp |

## 本文件说明

- 本题**未提交**（任务要求不提交）。
- 解法推导写在 `work/easy/loj-3226.cpp` 头部注释 [1]-[5]。
