# LibreOJ #6235「区间素数个数」

- 题目页：<https://loj.ac/p/6235>
- 题型：Traditional；标签：数学、数论、DP、**洲阁筛**
- 判分：提交 3602，通过 1871 ⇒ AC 率 **51.94%**（≈0.519）
- 抓取时间：2026-12-05；原始 JSON 见同目录 [`loj6235_statement.raw.json`](loj6235_statement.raw.json)（sha256 `994931ad…a624953`，1189 B）
- 取题请求（**带 `samples: true`**）：

```json
POST https://api.loj.ac/api/problem/getProblem
{"id":6235,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}
```

## 题号身份核对（判据 338/349）

| 项 | 值 | 结论 |
|---|---|---|
| API 返回 `meta.id` / `meta.displayId` | 6235 / 6235 | 与 URL 题号一致 |
| API 返回 `title` | **区间素数个数** | 与请求题名逐字一致 |
| 反查 `queryProblemSet{keyword:"区间素数个数"}` | `count:1`，唯一命中 id=6235，title 相同 | 无同名冲突、无张冠李戴 |
| AC 统计 | 1871 / 3602 = 0.5194 | 与题面给出 0.519 吻合 ⇒ 同一题 |

**不是**「区间 [l,r] 内素数个数」那类题：题面明确是「求 $1\sim n$ 之间素数个数」，输入只有一个 $n$（无 $l,r$，无多组询问）。

## 题目描述

求 $1\sim n$ 之间素数个数。

## 输入格式

一行一个数 $n$。

## 输出格式

一行一个数，表示答案。

## 样例

题面「样例」段正文写的是 $2,3,5,7$（即样例解释：$1\sim 10$ 里的素数），机器可读样例在 `samples` 字段：

### 样例输入

```text
10
```

### 样例输出

```text
4
```

## 数据范围与提示

对于 $100\%$ 的数据，$2 \le n \le 10^{11}$。

- 值域：$n \in [2,\,10^{11}]$，仅一档，无子任务、无部分分。
- **无模数**（答案就是素数个数本身，不取模）。
- 答案量级：$\pi(10^{11}) = 4118054813 > 2^{31}-1 = 2147483647$ ⇒ **答案必须用 64 位整数**（这是本题最隐蔽的坑）。
- 时空：官方页面为 JS SPA，`getProblem` 不回传 timeLimit/memoryLimit；按标签「洲阁筛」与 $10^{11}$ 量级，采用 $O(n^{3/4})$ 时间、$O(\sqrt n)$ 内存的洲阁筛（Lucy_Hedgehog 型素数计数），实测见 [`loj-6235.selfcheck.md`](loj-6235.selfcheck.md)。
