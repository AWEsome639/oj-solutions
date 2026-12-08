# LOJ-2122 「HEOI2015」小 Z 的房间 —— 题面（完整落盘）

- 来源：LibreOJ（`https://loj.ac/p/2122`）
- 抓取方式：`POST https://api.loj.ac/api/problem/getProblem`，body 含 `id=2122, localizedContentsOfLocale=zh_CN, samples=true, tagsOfLocale=zh_CN, judgeInfo=true`
- 抓取时间：2026-12-05（快照文件 `/tmp/loj_stmt/2122.json`）
- API 返回：`meta.id = 2122`，`meta.displayId = 2122`（同号），`type = Traditional`，`isPublic = true`，`submittable = true`
- 限制：`timeLimit = 1000 ms`，`memoryLimit = 256 MiB`
- 评测：`checker = lines`（逐行，`caseSensitive = true`），`runSamples = true`
- 子任务：`subtasks = null`（无子任务，只有一个 100% 数据点组）
- 标签：`2015`、`矩阵树定理`、`HEOI`
- 榜单（`loj_problems_index.json` 2026-12-03 快照）：AC 356 / 提交 670 = 53.13%（sub ≥ 250，无坏标签）

## 题目描述

小 Z 突然有了一个大房子，房子里面有一些房间。事实上，小 Z 的房子可以看做是一个包含 $n \times m$ 个格子的格状矩形，每个格子是一个房间或者是一个柱子。在一开始的时候，相邻的格子之间都有墙隔着。

小 Z 想要打通一些相邻房间的墙，使得所有房间能够互相到达。在此过程中，小 Z 不能把房子给打穿，或者打通柱子（以及柱子旁边的墙）。同时，小 Z 不希望在房子中有小偷的时候会很难抓，所以你希望任意两个房间之间都只有一条通路。现在，小 Z 希望统计一共有多少种可行的方案。你能帮帮他吗？

## 输入格式

第一行两个数分别表示 $n$ 和 $m$。  
接下来 $n$ 行，每行 $m$ 个字符，每个字符都会是 `.` 或者 `*`，其中 `.` 代表房间，`*` 代表柱子。

## 输出格式

一行一个整数，表示合法的方案数 $\mod 10^9$。

## 数据范围与提示

对于 $100\%$ 的数据，$n, m \leq 9$。

## 样例（官方，共 1 组）

### 样例 1 输入
```
3 3
...
...
.*.
```

### 样例 1 输出
```
15
```

## 原始 sections（API 原文，供核对）

| sectionTitle | type | text |
|---|---|---|
| 题目描述 | Text | 见上（逐字一致，原文含 `\r\n`） |
| 输入格式 | Text | 见上 |
| 输出格式 | Text | 见上 |
| 样例 | Sample | `sampleId = 0`，`text` 为空，真实数据在 `samples[0]` |
| 数据范围与提示 | Text | `对于 $100 \%$ 的数据，$n, m \leq 9$。` |

## `samples[0]` 原文（逐字节）

```
inputData  = "3 3\n...\n...\n.*."
outputData = "15"
```

注意：API 返回的 `inputData` **没有**末尾换行；样例第 3 行是 `.*.`（柱子在第 3 行第 2 列，不是正中心）。
