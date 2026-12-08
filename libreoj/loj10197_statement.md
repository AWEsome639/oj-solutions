# LOJ-10197 「一本通 6.2 例 1」Prime Distance

| 项 | 值 |
|---|---|
| displayId | 10197 |
| API id | 10197（`getProblem` 返回 `meta.id = meta.displayId = 10197`） |
| 标题 | 「一本通 6.2 例 1」Prime Distance |
| 原题来源 | Waterloo local；题面详见 [POJ 2689](http://poj.org/problem?id=2689) |
| AC / 提交 | 1292 / 5150 = 25.09%（`loj_problems_index.json` 2026-12-03 快照，sub ≥ 250） |
| 标签 | 数论, 埃氏筛及欧拉筛（无坏标签） |
| 限制 | 1000 ms / 512 MiB；`type = Traditional`（非交互、非提交答案、无文件 IO） |
| 评测 | `checker = lines`，`caseSensitive = true`，`subtasks = null`（单组全量数据） |

## 题目描述

**原题来自：Waterloo local，题面详见 [POJ 2689](http://poj.org/problem?id=2689)**

给定两个整数 $L,R$，求闭区间 $[L,R]$ 中相邻两个质数差值最小的数对与差值最大的数对。当存在多个时，输出靠前的素数对。

## 输入格式

多组数据。每行两个数 $L,R$。

## 输出格式

详见输出样例。

## 样例

### 样例 1 输入

```
2 17
14 17
```

### 样例 1 输出

```
2,3 are closest, 7,11 are most distant.
There are no adjacent primes.
```

## 数据范围与提示

对于全部数据，$1\le L\lt R\lt 2^{31},R-L\le 10^6$。

补充（从题面与数据范围直接可得，不是原题额外条件）：

- 输入为多组，直到 EOF；每组一行两个整数。
- $R \le 2^{31}-1 = 2147483647$，因此 $\lfloor\sqrt{R}\rfloor \le 46340$。
- 输出格式严格为两种之一（注意逗号后无空格、句末有英文句点）：
  - `a,b are closest, c,d are most distant.`
  - `There are no adjacent primes.`
- 「靠前的素数对」：最小/最大差值出现并列时，取两个素数都更小（扫描序更早）的那一对。

## 原始 judgeInfo（getProblem 返回）

```json
{"timeLimit": 1000, "memoryLimit": 512, "runSamples": true, "subtasks": null,
 "checker": {"type": "lines", "caseSensitive": true}}
```

## 原始 meta（getProblem 返回）

```json
{"id": 10197, "displayId": 10197, "type": "Traditional",
 "publicTime": "2018-08-06T18:04:03.000Z", "isPublic": true, "ownerId": 5097,
 "locales": ["zh_CN"]}
```
