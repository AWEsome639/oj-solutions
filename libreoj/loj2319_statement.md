# LOJ #2319 「NOIP2017」列队

> 题面来源：`POST https://api.loj.ac/api/problem/getProblem`（`{"id":2319,"localizedContentsOfLocale":"zh_CN","samples":true,"tagsOfLocale":"zh_CN","judgeInfo":true}`，2026-12-07 06:5x 抓取，逐字保留）

> 核对：**API `meta.id = 2319`，`meta.displayId = 2319`**（二者相同，无判据 408 的错位）。
> 统计（live `queryProblemSet` 2026-12-07 06:5x）：提交 **3184** / 通过 **819**，AC 率 **25.72%**（sub = 3184 >= 250，判据 366 满足）。
> judgeInfo：`checker = {"type":"lines","caseSensitive":true}`（无 SPJ，判据 388）；`fileIo = null`（判据 385）；900 ms / 512 MiB；`submittable = true`；`subtasks = null`。
> 标签：数据结构、2017、离线、树状数组、NOIP。
> 未做核对：`querySubmission(problemId=2319, submitter="Andrew_Oscar", takeCount=5)` -> `{"submissions":[]}`（判据 422 最终版）。
> 同题核查：live `queryProblemSet(keyword="列队")` 只有 2319 / 2551(JSOI2018 列队，另一道题) / 6969 三条；题面内容「NOIP2017 列队」仅 2319 一条，无同题异号。

## 题目描述

Sylvia 是一个热爱学习的女孩子。

前段时间， Sylvia 参加了学校的军训。众所周知，军训的时候需要站方阵。 Sylvia 所在的方阵中有 $n \times m$ 名学生，方阵的行数为 $n$，列数为 $m$。

为了便于管理，教官在训练开始时，按照从前到后，从左到右的顺序给方阵中的学生从 $1$ 到 $n \times m$ 编上了号码（参见后面的样例）。即：初始时，第 $i$ 行第 $j$ 列的学生的编号是 $(i − 1) \times m + j$。

然而在练习方阵的时候，经常会有学生因为各种各样的事情需要离队。在一天中，一共发生了 $q$ 件这样的离队事件。每一次离队事件可以用数对 $(x, y) (1\le x\le n,
1\le y\le m)$ 描述， 表示第 $x$ 行第 $y$ 列的学生离队。

在有学生离队后，队伍中出现了一个空位。为了队伍的整齐，教官会依次下达这样的两条指令：

1. 向左看齐。这时第一列保持不动，所有学生向左填补空缺。不难发现在这条指令之后，空位在第 $x$ 行第 $m$ 列。

2. 向前看齐。这时第一行保持不动，所有学生向前填补空缺。不难发现在这条指令之后，空位在第 $n$ 行第 $m$ 列。

教官规定不能有两个或更多学生同时离队。即在前一个离队的学生归队之后，下一个学生才能离队。因此在每一个离队的学生要归队时，队伍中有且仅有第 $n$ 行第 $m$ 列一个空位，这时这个学生会自然地填补到这个位置。

因为站方阵真的很无聊，所以 Sylvia 想要计算每一次离队事件中，离队的同学的编号是多少。

注意：每一个同学的编号不会随着离队事件的发生而改变，在发生离队事件后方阵中同学的编号可能是乱序的。


## 输入格式

输入共 $q+1$ 行。

第 $1$ 行包含 $3$ 个用空格分隔的正整数 $n, m, q$，表示方阵大小是 $n$ 行 $m$ 列，一共发生了 $q$ 次事件。

接下来 $q$ 行按照事件发生顺序描述了 $q$ 件事件。每一行是两个整数 $x, y$， 用一个空格分隔， 表示这个离队事件中离队的学生当时排在第 $x$ 行第 $y$ 列。


## 输出格式

按照事件输入的顺序，每一个事件输出一行一个整数，表示这个离队事件中离队学生的编号。


## 数据范围与提示

<!-- BEGIN: Migrated markdown table -->

| 测试点编号 | $n$ | $m$ | $q$ | 其他约定 |
|:-:|:-:|:-:|:-:|:-:|
| $1\sim 6$ | $\le 1000$ | $\le 1000$ | $\le 500$ | 无 |
| $7\sim 10$ | $\le 5 \times 10^{4}$ | $\le 5 \times 10^{4}$ | $\le 500$ | 无 |
| $11,12$ | $=1$ | $\le 10^{5}$ | $\le 10^{5}$ | 所有事件 $x=1$ |
| $13,14$ | $=1$ | $\le 3\times 10^{5}$ | $\le 3\times 10^{5}$ | 所有事件 $x=1$ |
| $15,16$ | $\le 3 \times 10^{5}$ | $\le 3\times 10^{5}$ | $\le 3\times 10^{5}$ | 所有事件 $x=1$ |
| $17,18$ | $\le 10^{5}$ | $\le 10^{5}$ | $\le 10^{5}$ | 无 |
| $19,20$ | $\le 3 \times 10^{5}$ | $\le 3 \times 10^{5}$ | $\le 3 \times 10^{5}$ | 无 |

<!-- Migrated from original HTML table:
<table class='ui table'>
	<thead>
		<tr>
			<th style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'>测试点编号</td>
			<th style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $n$ </td>
			<th style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $m$ </td>
			<th style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $q$ </td>
			<th style='text-align: center'>其他约定</td>
		</tr>
	</thead>
	<tbody>
		<tr>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $1\sim 6$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 1000$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 1000$ </td>
			<td rowspan='2' style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 500$ </td>
			<td rowspan='2' style='text-align: center'>无</td>
		</tr>
		<tr>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $7\sim 10$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 5 \times 10^{4}$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 5 \times 10^{4}$ </td>
		</tr>
		<tr>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $11,12$ </td>
			<td rowspan='2' style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $=1$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 10^{5}$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 10^{5}$ </td>
			<td rowspan='3' style='text-align: center'>所有事件 $x=1$ </td>
		</tr>
		<tr>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $13,14$ </td>
			<td rowspan='2' style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 3\times 10^{5}$ </td>
			<td rowspan='2' style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 3\times 10^{5}$ </td>
		</tr>
		<tr>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $15,16$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 3 \times 10^{5}$ </td>
		</tr>
		<tr>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $17,18$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 10^{5}$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 10^{5}$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 10^{5}$ </td>
			<td rowspan='2' style='text-align: center'>无</td>
		</tr>
		<tr>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $19,20$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 3 \times 10^{5}$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 3 \times 10^{5}$ </td>
			<td style='text-align: center; border-right: rgba(34, 36, 38, 0.1) 1px solid;'> $\le 3 \times 10^{5}$ </td>
		</tr>
	</tbody>
</table>
-->

<!-- END: Migrated markdown table -->

数据保证每一个事件满足 $1\leq x \leq n,1\leq y \leq m$


## 官方样例（共 1 组，逐字，含首尾空白）

### 样例 1 输入

```text
2 2 3
1 1
2 2
1 2
```

### 样例 1 输出

```text
1
1
4
```

---

## 解法摘要（`work/easy/loj-2319.cpp`）

- **模型**：把方阵拆成 `n` 个行序列 `R_i`（第 `1..m-1` 列，按列序）+ 1 个末列序列 `C`（第 `m` 列，按行序）。任一次事件只做四件事：取 `R_x` 的第 `y` 个（`y<m`）、取 `C` 的第 `x` 个、把 `C` 那个压入 `R_x` 尾部、把 `R_x` 那个压入 `C` 尾部；`y==m` 时退化为「取 `C` 第 `x` 个再压回尾部」。
- **数据结构**：`C` 用 0/1 存在性 Fenwick（`k` 小值 select）；每行一棵**动态开点线段树**，区间 `[1, m-1+q+2]`，**空节点语义 = 「该区间里 ≤ m-1 的位置全在、其余全空」**，因此新行零内存、惰性建立；排名 `k` 的元素用左儿子计数下降 `O(log)`。位置 `p ≤ m-1` 的原值 `(i-1)m+p`，`p > m-1` 查该行附加表。
- **复杂度**：时间 `O((n+q) log(n+q))`；内存 `O(n + q log(m+q))`（每次事件 ≤ 42 个新节点，池 `44q+8`，实测最坏 `1.12e7` 节点 = 154 MiB）。
- **证明**：对事件归纳。左移 = 删行内第 `y` 个且保序；列上移 = 删 `C` 第 `x` 个；两人各自进入 `C` / `R_x` 尾部 —— 逐步与真实过程一一对应，故每次输出即离队学生编号（详见源码 `Correctness` 段）。

## 自检与验证记录（2026-12-07）

| 项 | 结果 |
|---|---|
| 官方样例 | `1 1 4` 逐字一致 |
| 自造反例 e1–e6 | `m=1`、`n=1`、`n=m=1`、`q=0`、附加位回落（`p>m-1`）、`n=m=1e5` 值 9999999999 全部与手工推演/惰性 oracle 一致 |
| 小数据对拍 | `brute`（稠密矩阵）+ `brute2`（惰性行物化）双 oracle 在 306 例上互相一致；解对 `brute` 共 1040 例（600+400+40）0 失配 |
| 大数据对拍 | 12 组含 `big09`(1e3×1e3, q=1e5)、`big10`(2e5 事件)、`big12` 均与 oracle 一致 |
| 读数鲁棒性 | `-DLOJ_READ_BUF=13` 重编译后 318 例全部一致（防「数字跨缓冲区被截断」，本轮真的踩到并修掉） |
| ASan+UBSan | 6 组 `n=m=q=3e5` 极限 + big09–12，`rc=0`、stderr 0 字节、输出与 `-O2` 逐字相同 |
| 变异测试 | 10 个非等价变异全灭（A 组 7 个结构性、B 组 2 个 int 溢出、D 组 1 个读数截断）+ 负对照被抓；3 个等价变异存活且已写明等价原理 |
| 性能 | 最慢 0.30 s（900 ms 限），峰值 RSS 154 MiB（512 MiB 限） |
| 纯 ASCII | `wc -c == wc -m == 10230`，非 ASCII 行 0 |
