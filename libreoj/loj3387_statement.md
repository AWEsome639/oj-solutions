# LibreOJ #3387「NOIP2020」字符串匹配

- 题目页：https://loj.ac/p/3387
- **displayId = 3387，API id = 40790**（判据 408：index 的 key 是 displayId，`getProblem` 必须传 `id` 字段）
- 统计数据：提交 **1632** / 通过 **484**（AC 率 **29.66%**，≥ 250，判据 366 通过；来源 `loj_problems_index.json`，快照 2026-12-03）
- 标签：`文件 IO`、`字符串`、`NOIP`、`2020`；类型 Traditional，可提交
- 判分：`fileIo = string.in / string.out`（判据 385：必须保留 `freopen`）；checker = `lines`（大小写不敏感）；无子任务（`subtasks = 0`）；`runSamples = true`
- 提交状态核对：`POST /api/submission/querySubmission`（`problemId = 40790`，`submitter = Andrew_Oscar`）返回 `"submissions": []` ⇒ LOJ 端从未提交过
- 题面来源：`POST https://api.loj.ac/api/problem/getProblem`，body `{"id":40790,"localizedContentsOfLocale":"zh_CN","samples":true,"judgeInfo":true}`（2026-12-06 抓取）
- 备注：样例 3、样例 4 在原题面里只以附加文件（`string3.in/.ans`、`string4.in/.ans`）形式出现，题面无内联数据；官方内联样例为样例 1、样例 2，下文逐字保留。
- 样例 1/2 的输出在 API 里末尾换行不一致（样例 1 有、样例 2 无）；本解法按常规每行 `printf("%lld\n")`，LOJ 的 `lines` checker 忽略行尾空行。

---

## 题目描述

小 C 学习完了字符串匹配的相关内容，现在他正在做一道习题。

对于一个字符串 $S$，题目要求他找到 $S$ 的所有具有下列形式的拆分方案数：
$S = ABC$，$S = ABABC$，$S = ABAB\cdots ABC$，其中 $A$，$B$，$C$ 均是非空字符串，且 $A$ 中出现奇数次的字符数量不超过 $C$ 中出现奇数次的字符数量。

更具体地，我们可以定义 $AB$ 表示两个字符串 $A, B$ 相连接，例如 $A = \text{aab}$，$B = \text{ab}$，则 $AB = \text{aabab}$。

并递归地定义 $A^1 = A$，$A^n = A^{n-1}A$（$n\ge2$ 且为正整数）。例如 $A = \text{abb}$，则 $A^3 = \text{abbabbabb}$。

则小 C 的习题是求 $S = (AB)^iC$ 的方案数，其中 $F(A)\le F(C)$，$F(S )$ 表示字符串 $S$ 中出现奇数次的字符的数量。两种方案不同当且仅当拆分出的 $A$、$B$、$C$ 中有至少一个字符串不同。

小 C 并不会做这道题，只好向你求助，请你帮帮他。

## 输入格式

从文件 `string.in` 中读入数据。

本题有多组数据，输入文件第一行一个正整数 $T$ 表示数据组数。

每组数据仅一行一个字符串 $S$，意义见题目描述。$S$ 仅由英文小写字母构成。


## 输出格式

输出到文件 `string.out` 中。

对于每组数据输出一行一个整数表示答案。

## 样例 1

输入：

```text
3
nnrnnr
zzzaab
mmlmmlo
```

输出：

```text
8
9
16
```

说明：

对于第一组数据，所有的方案为：

1. $A=\color{blue}{\texttt{n}}$，$B=\color{blue}{\texttt{nr}}$，$C=\color{blue}{\texttt{nnr}}$。
2. $A=\color{blue}{\texttt{n}}$，$B=\color{blue}{\texttt{nrn}}$，$C=\color{blue}{\texttt{nr}}$。
3. $A=\color{blue}{\texttt{n}}$，$B=\color{blue}{\texttt{nrnn}}$，$C=\color{blue}{\texttt{r}}$。
4. $A=\color{blue}{\texttt{nn}}$，$B=\color{blue}{\texttt{r}}$，$C=\color{blue}{\texttt{nnr}}$。
5. $A=\color{blue}{\texttt{nn}}$，$B=\color{blue}{\texttt{rn}}$，$C=\color{blue}{\texttt{nr}}$。
6. $A=\color{blue}{\texttt{nn}}$，$B=\color{blue}{\texttt{rnn}}$，$C=\color{blue}{\texttt{r}}$。
7. $A=\color{blue}{\texttt{nnr}}$，$B=\color{blue}{\texttt{n}}$，$C=\color{blue}{\texttt{nr}}$。
8. $A=\color{blue}{\texttt{nnr}}$，$B=\color{blue}{\texttt{nn}}$，$C=\color{blue}{\texttt{r}}$。

## 样例 2

输入：

```text
5
kkkkkkkkkkkkkkkkkkkk
lllllllllllllrrlllrr
cccccccccccccxcxxxcc
ccccccccccccccaababa
ggggggggggggggbaabab
```

输出：

```text
156
138
138
147
194
```

说明：

（题面未给文字说明）

## 样例 3

见附加文件中的 [`string3.in`](file:string3.in) 与 [`string3.ans`](file:string3.ans)。

## 样例 4

见附加文件中的 [`string4.in`](file:string4.in) 与 [`string4.ans`](file:string4.ans)。

## 数据范围与提示

| 测试点编号  | $\vert S\vert \le $ |       特殊限制       |
| :---------: | :-------: | :------------------: |
|  $1\sim 4$  |   $10$    |          无          |
|  $5\sim 8$  |   $100$   |          无          |
| $9\sim 12$  |  $1000$   |          无          |
| $13\sim 14$ | $2^{15}$  | $S$ 中只包含一种字符 |
| $15\sim 17$ | $2^{16}$  | $S$ 中只包含两种字符 |
| $18\sim 21$ | $2^{17}$  |          无          |
| $22\sim 25$ | $2^{20}$  |          无          |


对于所有测试点，保证 $1\le T\le5$，$1\le |S|\le 2^{20}$。

## 评测信息（judgeInfo）

| 项 | 值 |
|---|---|
| 时间限制 | 1000 ms |
| 空间限制 | 512 MiB |
| 文件 IO | `string.in` / `string.out` |
| checker | `lines`（caseSensitive = false） |
| 子任务 | 无（25 个测试点整体判分） |
| runSamples | true |

## 子任务覆盖表（题面无 subtask，按测试点分段）

| 测试点 | $|S|$ | 特殊限制 | 本解法 |
|---|---|---|---|
| 1~4 | $\le 10$ | 无 | 同一 $O(n\log n + 26n)$ 解法（小数据任意实现都能过） |
| 5~8 | $\le 100$ | 无 | 同上 |
| 9~12 | $\le 1000$ | 无 | 同上 |
| 13~14 | $\le 2^{15}$ | 只有一种字符 | Z 在周期串上取最大值，`imax` 由 $(n-1)/L$ 截住 |
| 15~17 | $\le 2^{16}$ | 只有两种字符 | 奇偶掩码只有 3 种取值，直方图退化为 3 桶 |
| 18~21 | $\le 2^{17}$ | 无 | 同上 |
| 22~25 | $\le 2^{20}$ | 无 | 最坏 $\sum_L n/L = O(n\log n)\approx 1.4\times10^7$ 次查表 |

## 选题理由

- 题意清晰：求 $S=(AB)^iC$ 的拆分方案数，$F(A)\le F(C)$；没有交互、没有浮点、没有取模。
- 官方样例 1 拆解（`nnrnnr` → 8）与样例 2 五条 20 字符串（156/138/138/147/194）足以检验 $i\ge2$、周期、奇偶性三类边界。
- 数据范围 $|S|\le 2^{20}$、$T\le5$，逼迫 $O(n\log n)$；$O(n^2)$ 过不了，正好可以拿暴力当 oracle 对拍。
- 新题：LOJ 未提交过（`querySubmission` 空），不在 90 分钟 AC 名单，不在禁做清单。

## 算法摘要（完整推导见 .cpp 头部注释）

1. 设 $L=|A|+|B|\ge2$、$a=|A|\in[1,L-1]$、$p=iL$。拆分由 $(L,i,a)$ 唯一确定，$C=S[p..n)$ 非空要求 $p\le n-1$。
2. $(AB)^i$ 是 $S$ 的前缀且以 $L$ 为周期 $\iff z[L]\ge(i-1)L$，故 $i\le \min(1+\lfloor z[L]/L\rfloor,\ \lfloor (n-1)/L\rfloor)$。
3. $F$ 只依赖 26 位奇偶掩码：`prefMask[a]`、`sufMask[p]` 的 popcount。固定 $L$ 时 $a$ 的集合恒为 $1..L-1$，阈值 $F(C)$ 只随 $i$ 变。
4. 随 $L$ 增大把 $g(L-1)$ 插入 27 桶直方图，做一次 27 项前缀和 `cum`，每个 $(L,i)$ 查一次 `cum[popcount(sufMask[iL])]`。

复杂度：$O(n\log n + 26n)$ 时间、$O(n)$ 空间（每个测试串）；答案最大 $\Theta(n^2)$，用 64 位。

## 自造测试（详见交付报告）

1. **穷举全部二进制串**：长度 2..10 的所有 `a/b` 串（2044 条），与 $O(n^3)$ 暴力逐条比对 → 0 失配。
2. **随机混合串**：1510 条（长度 1..14，字母表大小 1/3/4/26 混合），与暴力比对 → 0 失配。
3. **边界串**：`a`、`aa`、`ab`、`aaa`、`aba`、`aab`、`abab`、`abcabc`、20 个 `a`、`(ab)^10` → 全对。
4. **极限压力**：`|S|=2^{20}` 全 `a` / 随机 `ab` / 周期 2，单串 57–63 ms；$T=5$ 且每条 $2^{20}$ 全 `a` 共 348 ms（限 1000 ms）。

## 自检清单

- [x] 题面落盘（含官方样例 1、2 逐字；样例 3、4 为附加文件、题面无内联数据）
- [x] 查旧稿：`work/easy/loj-3387.cpp` 不存在；`已完成题号-API-1206.txt` 无 3387
- [x] 子任务覆盖表（见上，按 25 个测试点分段）
- [x] 推导证明进注释（.cpp 头部：参数化、Z 判周期、直方图计数、不重不漏）
- [x] 构造题下界：本题是计数题，无构造下界要求
- [x] 闭合公式端点：$i=1$（$ABC$）与 $i=\lfloor(n-1)/L\rfloor$ 两端都枚举到；$L=2$ 与 $L=n-1$ 两端也覆盖
- [x] $n<3$ 时答案 0；$p\le n-1$ 保证 $C$ 非空；$a\in[1,L-1]$ 保证 $A,B$ 非空
- [x] 无 clamp、无浮点、无位运算移位（`1 << (s[i]-26)` 最大 25）、无模逆
- [x] 纯 ASCII（`wc -c == wc -m`）
- [x] fileIo 保留 `freopen`（判据 385/393）
- [x] 对拍 + 变异分组 + 负对照 0
- [x] ASan+UBSan 在 $|S|=2^{20}$ 极限串上运行

