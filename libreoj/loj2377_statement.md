# LOJ #2377 「AHOI2013」差异

来源：<https://loj.ac/p/2377>（`getProblem` 回包 `meta.id = 2377 = meta.displayId = 2377`，判据 367 无陷阱）
采集：2026-12-06 07:2x，`POST https://api.loj.ac/api/problem/getProblem`
body `{"id":2377,"localizedContentsOfLocale":"zh_CN","samples":true,"tagsOfLocale":"zh_CN","judgeInfo":true}`

## 判题信息

- 类型：Traditional（标准输入输出），`submittable = true`
- `judgeInfo`：timeLimit = **1000 ms**，memoryLimit = **512 MiB**，
  checker = `{"type":"lines","caseSensitive":true}`，`runSamples = true`，
  **无 `fileIo` 字段 ⇒ 不加 freopen**（判据 385/393）
- `subtasks = null` ⇒ 传统题，无子任务分档，按整题 100 分计
- 统计（2026-12-06 07:22 实时 `queryProblemSet keyword=差异`）：
  **AC 816 / sub 1855 = 43.99%**（sub = 1855 ≥ 250，判据 366 满足）
- tags：2013 / AHOI

## 题目描述

给定一个长度为 $n$ 的字符串 $S$，令 $T_i$ 表示它从第 $i$ 个字符开始的后缀，求：

$$\sum_{1 \le i < j \le n} \operatorname{len}(T_i)+\operatorname{len}(T_j)-2\operatorname{lcp}(T_i,T_j)$$

## 输入格式

一行，一个字符串 $S$。

## 输出格式

一行，一个整数，表示所求值。

## 样例

### 样例 1

输入：
```
ababc
```
输出：
```
54
```

**样例核对（手算）**：$T_1..T_5$ 为 `ababc, babc, abc, bc, c`。
长度部分 $\sum_{i<j}(\operatorname{len}T_i+\operatorname{len}T_j)=(n-1)\cdot n(n+1)/2=4\times15=60$；
十对后缀的 LCP 和为 $2+1=3$（只有 `ababc&abc` 的 LCP 为 2，`babc&bc` 的 LCP 为 1），
故答案 $=60-2\times3=54$。

## 数据范围与提示

对于 $100\%$ 的数据，$2 \le n \le 500000$。

字符串按字节读入（LOJ 该题输入为普通文本，不含空格与空行）；本题无多组数据，只读一行。

## 备注

- 原题：AHOI 2013「差异」。本题不依赖任何跨站编号，全部信息以 LOJ 的 `getProblem` 回包为准。
- 单点时限 1000 ms / 512 MiB；标准解为「后缀数组 + Kasai + 单调栈」（见 `loj-2377.cpp` 与 `loj2377_verify.md`）。
