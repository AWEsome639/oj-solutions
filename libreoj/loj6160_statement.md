# LibreOJ #6160「美团 CodeM 初赛 Round A」二分图染色

## 0. 落盘溯源

| 项 | 值 |
|---|---|
| 题面页 | https://loj.ac/p/6160 |
| API endpoint | `POST https://api.loj.ac/api/problem/getProblem` |
| API 请求体 | `{"id":6160,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}` |
| 返回 `meta.id` | **6160**（= URL 题号，无需 `queryProblemSet` 反查） |
| 返回 `meta.displayId` | 6160 |
| 返回 `meta.type` | Traditional |
| 返回 `meta.locales` | `["zh_CN"]` |
| 标题核对 | 「美团 CodeM 初赛 Round A」二分图染色 ✅ 与任务给定标题逐字一致 |
| 抓取时间 | 2026-12-05 15:56 (+08:00) |
| 原始 JSON | `/tmp/loj6160_raw.json`（1408 bytes，未截断） |

## 1. 题目描述

给定一个完全二分图，图的左右两边的顶点数目相同。我们要把图中的每条边染成红色、蓝色、或者绿色，并使得任意两条红边不共享端点、同时任意两条蓝边也不共享端点。计算所有满足条件的染色的方案数，并对 $10^{9}+7$ 取模。

## 2. 输入格式

二分图单边的顶点数目 $n$。

## 3. 输出格式

输出一个整数，即所求的答案。

## 4. 样例

### 样例 1

输入：

```
2
```

输出：

```
35
```

（`samples` 数组原文：`[{"inputData":"2","outputData":"35"}]`，仅此 1 组样例。）

## 5. 数据范围与提示

$$n \leq 10^{7}$$

**模数：$10^{9}+7$（质数）。**

## 6. 标签（`tagsOfAllLocales` 原文）

| id | color | zh_CN | en_US |
|---|---|---|---|
| 12 | pink | 数学 | Math |
| 67 | olive | 容斥原理 | Inclusion-Exclusion Principle |
| 68 | olive | 组合计数 | Combinatorics |

## 7. 题意转写与关键观察

图是 $K_{n,n}$（左右各 $n$ 个点，共 $n^2$ 条边）。

- 「任意两条红边不共享端点」$\iff$ 红边集合 $R$ 是一个**匹配**（matching）。
- 「任意两条蓝边不共享端点」$\iff$ 蓝边集合 $B$ 是一个**匹配**。
- 每条边只能染一种颜色，故还必须有 $R \cap B = \varnothing$（**边不交**；注意两个匹配**可以共用顶点**，只禁止共用边）。
- 其余边全部染绿，绿色由 $(R,B)$ 唯一确定。

故答案 $= \#\{(R,B) : R,B \text{ 均为匹配},\ R\cap B=\varnothing\}$，无绿色自由度。

## 8. 子任务覆盖表

本题在 LOJ 上没有显式 subtask 结构（仅一条 $n\le 10^7$ 的整体限制），按值域分档自测：

| 编号 | 覆盖范围 | 检验方式 | 期望 |
|---|---|---|---|
| S1 | $n = 0$（边界） | 直接运行 | 输出 `1`（空图 1 种染色） |
| S2 | $n = 1$ | 直接运行 + 暴力枚举 3 条边 | `3` |
| S3 | $n = 2$ | 官方样例 + 暴力枚举 $3^4$ | `35` |
| S4 | $n = 3$ | 暴力枚举 $3^9=19683$ 对拍 | 与暴力一致 |
| S5 | $n=1..9$ | 暴力枚举 + 公式对拍 | 全一致 |
| S6 | $n = 10^7$（最大） | 计时 + 内存 | AC 且时间/空间达标 |
| S7 | 模数边界 | 中间量均 `long long` + 每步取模 | 无溢出 |

## 9. 公式（推导见 `loj6160_proof.md`）

记
$$g(m)=\sum_{k=0}^{m}\binom{m}{k}^{2}k!$$
为 $K_{m,m}$ 的匹配数（等价于 $m$ 元集上部分置换 / partial injection 的个数），$g(0)=1,\ g(1)=2$。

则
$$\boxed{\ \text{Ans}=\sum_{s=0}^{n}(-1)^{s}\binom{n}{s}^{2}s!\;g(n-s)^{2}\ }$$

其中 $g$ 用二阶线性递推 $O(n)$ 求出：
$$g(m)=2m\,g(m-1)-(m-1)^{2}g(m-2)\qquad(m\ge 2)$$

总复杂度 $O(n)$ 时间、$O(n)$ 空间（一个 `int` 数组存逆阶乘，$\approx 40$ MB @ $n=10^7$）。
