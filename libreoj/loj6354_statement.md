# LOJ #6354 「CodePlus 2018 4 月赛」最短路

> 题面来源：`POST https://api.loj.ac/api/problem/getProblem`（`{"id":6354,"judgeInfo":true,"samples":true,"localizedContentsOfLocale":"zh_CN"}`，2026-12-08 抓取，完整保留）

> 核对：`displayId = 6354`，API `meta.id = 6354`（二者相同），类型 Traditional，可提交。
> 统计：提交 **461** / 通过 **218**，AC 率 **47.29%**（≥250）。
> checker：`lines`（`caseSensitive: true`）；`judgeInfo.fileIo` 为空 ⇒ **不加 freopen**。
> 时限 1000 ms / 内存 256 MB；测试点：`N = 10^5`（子任务 6 为 `10^3`），`0 ≤ M ≤ 5×10^5`，`C ≤ 100`，`V_i ≤ 100`。

## 题目描述

在北纬 $91°$ ，有一个神奇的国度，叫做企鹅国。这里的企鹅也有自己发达的文明，称为企鹅文明。因为企鹅只有黑白两种颜色，所以他们的数学也是以二进制为基础发展的。

比如早在 $11101001$ 年前，他们就有了异或这样一个数学概念。如果你不知道异或是什么，请出门过墙左转到[这里](https://zh.wikipedia.org/wiki/%E9%80%BB%E8%BE%91%E5%BC%82%E6%88%96)。

再比如早在 $1000010$ 年前，他们的大科学家 `Penguin. Tu` 就提出了[图](https://zh.wikipedia.org/wiki/%E5%9B%BE_%28%E6%95%B0%E5%AD%A6%29#%E6%9C%89/%E7%84%A1_%E5%90%91%E5%9B%BE)和[最短路径](https://zh.wikipedia.org/wiki/%E6%9C%80%E7%9F%AD%E8%B7%AF%E9%97%AE%E9%A2%98)这样一些概念。

<hr>

企鹅国中有 $N$ 座城市，编号从 $1$ 到 $N$ 。

对于任意的两座城市 $i$ 和 $j$ ，企鹅们可以花费 $(i~\mathrm{xor}~j) \times C$ 的时间从城市 $i$ 走到城市 $j$ ，这里 $C$ 为一个给定的**常数**。

当然除此之外还有 $M$ 条**单向**的快捷通道，第 $i$ 条快捷通道从第 $F_i$ 个城市通向第 $T_i$ 个城市，走这条通道需要消耗 $V_i$ 的时间。

现在来自 **P**enguin **K**ingdom **U**niversity 的企鹅豆豆正在考虑从城市 $A$ 前往城市 $B$ 最少需要多少时间？

## 输入格式

从标准输入读入数据。

输入第一行包含三个整数 $N,M,C$ ，表示企鹅国城市的个数、快捷通道的个数以及题面中提到的给定的常数C。

接下来的 $M$ 行，每行三个正整数 $F_i,T_i,V_i$ $(1 \leq F_i \leq N , 1 \leq T_i \leq N , 1\leq V_i \leq 100 )$，分别表示对应通道的起点城市标号、终点城市标号和通过这条通道需要消耗的时间。

最后一行两个正整数 $A,B$ $(1 \leq C \leq 100 )$，表示企鹅豆豆选择的起点城市标号和终点城市标号。

## 输出格式

输出到标准输出。

输出一行一个整数，表示从城市 $A$ 前往城市 $B$ 需要的最少时间。

## 数据范围与提示

<!-- BEGIN: Migrated markdown table -->

| 子任务编号 | $N$ | $M$ | 子任务分值 |
|-|-|-|-|
| $1$ | $= 10^{5}$ | $= 0$ | $1$ |
| $2$ | $= 10^{5}$ | $= 1$ | $2$ |
| $3$ | $= 10^{5}$ | $= 3$ | $4$ |
| $4$ | $= 10^{5}$ | $= 10$ | $8$ |
| $5$ | $= 10^{5}$ | $= 10^{3}$ | $15$ |
| $6$ | $= 10^{3}$ | $\leq 5 \times 10^{5}$ | $15$ |
| $7$ | $= 10^{5}$ | $\leq 5 \times 10^{5}$ | $55$ |

<!-- Migrated from original HTML table:
<table class="ui celled center aligned table"><thead><tr><th rowspan="1">子任务编号</th><th rowspan="1">$N$ </th><th rowspan="1">$M$ </th><th rowspan="1">子任务分值</th></tr></thead><tbody><tr><td rowspan="1">$1$ </td><td rowspan="5">$= 10^{5}$ </td><td rowspan="1">$= 0$ </td><td rowspan="1">$1$ </td></tr><tr><td rowspan="1">$2$ </td><td rowspan="1">$= 1$ </td><td rowspan="1">$2$ </td></tr><tr><td rowspan="1">$3$ </td><td rowspan="1">$= 3$ </td><td rowspan="1">$4$ </td></tr><tr><td rowspan="1">$4$ </td><td rowspan="1">$= 10$ </td><td rowspan="1">$8$ </td></tr><tr><td rowspan="1">$5$ </td><td rowspan="1">$= 10^{3}$ </td><td rowspan="2">$15$ </td></tr><tr><td rowspan="1">$6$ </td><td rowspan="1">$= 10^{3}$ </td><td rowspan="2">$\leq 5 \times 10^{5}$ </td></tr><tr><td rowspan="1">$7$ </td><td rowspan="1">$= 10^{5}$ </td><td rowspan="1">$55$ </td></tr></tbody></table>
-->

<!-- END: Migrated markdown table --> 

活泼可爱的出题人给大家留下了下面这张图。

![whatisthis.jpg](https://i.loli.net/2018/04/02/5ac1bb2333c22.jpg)

<hr style='color: #ddd; margin-bottom: 1em'>

来自 [CodePlus](https://cp.thusaac.com/) 第 4 次月赛，清华大学计算机科学与技术系学生算法与竞赛协会 荣誉出品。  
Credit：idea 与命题/吴凯路　验题/张瀚文  
Git Repo：https://git.thusaac.org/publish/CodePlus4  
感谢腾讯公司对此次比赛的支持。

## 样例（API 原文，逐字）

### 样例 1 输入

```
4 2 1
1 3 1
2 4 4
1 4
```

### 样例 1 输出

```
5
```

### 样例 2 输入

```
7 2 10
1 3 1
2 4 4
3 6
```

### 样例 2 输出

```
34
```

## 子任务覆盖表

| 子任务 | 分值 | 限制 | 本解法覆盖 | 验证方式 |
|---|---|---|---|---|
| 1 | 1 | N=1e5, M=0 | 是（纯超立方 Dijkstra） | M=0 公式对拍 |
| 2 | 2 | N=1e5, M=1 | 是 | 随机对拍 |
| 3 | 4 | N=1e5, M=3 | 是 | 随机对拍 |
| 4 | 8 | N=1e5, M=10 | 是 | 随机对拍 |
| 5 | 15 | N=1e5, M=1e3 | 是 | 随机对拍 |
| 6 | 15 | N=1e3, M<=5e5 | 是（稠密通道） | N=1e3, M=5e5 计时 |
| 7 | 55 | N=1e5, M<=5e5 | 是 | 满规模计时 + ASan/UBSan |

## 解法摘要

把 `(i xor j)*C` 看成加权汉明度量：在 `V = 2^K > N` 个点 `{0..V-1}` 上建超立方，
`v` 与 `v xor 2^k` 连权 `2^k*C` 的边，再原样加入 M 条单向快捷通道，跑 Dijkstra，答案 `dist[B]`。

- 正确性：任意 G 边 `(i,j)` 可由“逐位翻转”在 H 中同价实现（`dist_H <= dist_G`）；
  反过来 H 中任意走法按“极大翻转段”合并成 G 的直接边，费用只减不增（`dist_G <= dist_H`）。
- 复杂度：`O((V*K + M) log V)`，`V < 2N <= 2^17`，`K <= 17`。

## 本地验证记录（2026-12-08）

- 编译：`g++ -std=c++14 -O2 -Wall -Wextra` 零告警；源文件纯 ASCII（非 ASCII 行数 0）。
- 官方样例逐字：样例 1 输出 `5`、样例 2 输出 `34`；与 API `outputData` 仅差行尾换行，`checker = lines` 按行比较可接受。
- 对拍：小规模 1500 组（`N<=9`，Floyd 稠密图 oracle）0 差异；中规模 400 组（`N<=300`、`M<=2000`，独立的稠密 Dijkstra oracle）0 差异。
- 负对照（变异）：把超立方边权故意写成 `C`（即 popcount 度量）后，1500 组对拍中 300 组报错 —— 证明对拍对“权重写错”这一错误类是敏感的。
- 自造反例 11 组全部通过：`N=1`、`A=B`、捷径优于异或、虚拟中间点（`N=4, 1->4` 需经过 5，答 5）、高位端点（`65535 ^ 65536 = 131071`）、`M=0` 闭式答案等。
- 满规模计时（`-O2`，本机）：`N=1e5, M=0` 0.01 s；`N=1e5, M=5e5` 0.02 s；`N=1e3, M=5e5` 0.04 s；全 1 权 `M=5e5` 0.03 s。时限 1000 ms。
- ASan + UBSan（`-O1 -g`）在上述四组满规模数据上 0 报错，输出与 `-O2` 完全一致。
