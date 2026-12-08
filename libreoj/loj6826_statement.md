# LOJ #6826 「THUPC 2022」rsraogps —— 题面落盘（完整）

> 抓取方式：`POST https://api.loj.ac/api/problem/getProblem`，body `{"id":42016,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`；抓取时间 2026-12-05。

> ⚠️ **判据 338 命中**：URL 题号 6826 不是 API 的 `id`。`getProblem(id=6826)` 返回 `NO_SUCH_PROBLEM`；用 `POST /api/problem/queryProblemSet` body `{"keyword":"rsraogps","locale":"zh_CN","skipCount":0,"takeCount":20}` 反查得 `meta.id = 42016`、`displayId = 6826`。


## 元信息

| 项 | 值 |
|---|---|
| API id | 42016 |
| Display id | 6826 |
| 标题 | 「THUPC 2022」rsraogps |
| 类型 | Traditional |
| 提交 / 通过 | 446 / 225（AC 率 0.5045）|
| 公开时间 | 2022-06-26T23:07:29.000Z |
| 标签 | 前缀和、差分、扫描线、THUPC、2022 |
| **模数** | **无**（要求输出精确整数，非取模）|

## 题目描述

给序列 $a_1,\dots,a_n$，$b_1,\dots,b_n$，$c_1,\dots,c_n$，

定义区间 $[l,r]$ 的价值为 $a_l,\dots,a_r$ 按位与，$b_l,\dots,b_r$ 按位或，$c_l,\dots,c_r$ 的最大公因数，这三者的乘积；

$m$ 次查询，每次查询给出区间 $[l,r]$，查询满足 $l\le l'\le r'\le r$ 的 $[l',r']$ 的价值之和。

## 输入格式

第一行两个整数 $n,m$；

第二行 $n$ 个整数 $a_1,\dots,a_n$；

第三行 $n$ 个整数 $b_1,\dots,b_n$；

第四行 $n$ 个整数 $c_1,\dots,c_n$；

接下来 $n$ 行，每行两个整数 $l,r$ 表示一次查询。

## 输出格式

共 $m$ 行，每行一个整数，表示对应的答案。

## 样例

```
【输入】
5 3
3 3 1 1 1
2 1 3 2 2
4 5 3 4 4
1 2
2 5
4 5
【输出】
48
63
24
```

## 数据范围与提示

对于 $100\%$ 的数据，$1\le n\le 10^6$，$1\le m\le 5\times 10^6$，$1\le a_i,b_i,c_i\le n$，$1\le l\le r\le n$。

建议使用高效的输入输出方式。

## 数据范围（逐子任务）

题面只给了一档（即 100% 档），无 Subtask 分档：

| Subtask | n | m | 值域 | 说明 |
|---|---|---|---|---|
| 1 (100%) | $1\le n\le 10^6$ | $1\le m\le 5\times10^6$ | $1\le a_i,b_i,c_i\le n$，$1\le l\le r\le n$ | 无模数；建议高效 IO |

## 关键量级（决定实现选择）

- $a_i\le n\le10^6<2^{20}$ ⇒ AND $\le 10^6$；$b_i\le n$ ⇒ OR $\le 2^{20}-1=1048575$；GCD $\le n$。
- 单区间价值 $v=A\cdot B\cdot C\le 10^6\times1048575\times10^6\approx1.049\times10^{18}$，**恰好放进 int64**（上界 $9.22\times10^{18}$）。
- 区间总数 $\le n(n+1)/2\approx5.0\times10^{11}$ ⇒ 答案上界 $\approx5.2\times10^{29}$，**必须 128 位整数**（`__int128` 上界 $1.7\times10^{38}$）。
- 中间量：$|D[l]|=\sum_{r'\ge l}v(l-1,r')\le1.05\times10^{24}$；$F[l]\le5.2\times10^{29}$；Fenwick 节点和 $\le3.2\times10^{30}$ —— 全部安全。

## 样例原始数据（逐字节，含行尾换行）

```
inputData  = "5 3\n3 3 1 1 1\n2 1 3 2 2\n4 5 3 4 4\n1 2\n2 5\n4 5\n"
outputData = "48\n63\n24\n"
```

## 纯文本题面（便于复制）

```
[题目描述]
给序列 $a_1,\dots,a_n$，$b_1,\dots,b_n$，$c_1,\dots,c_n$，

定义区间 $[l,r]$ 的价值为 $a_l,\dots,a_r$ 按位与，$b_l,\dots,b_r$ 按位或，$c_l,\dots,c_r$ 的最大公因数，这三者的乘积；

$m$ 次查询，每次查询给出区间 $[l,r]$，查询满足 $l\le l'\le r'\le r$ 的 $[l',r']$ 的价值之和。
[输入格式]
第一行两个整数 $n,m$；

第二行 $n$ 个整数 $a_1,\dots,a_n$；

第三行 $n$ 个整数 $b_1,\dots,b_n$；

第四行 $n$ 个整数 $c_1,\dots,c_n$；

接下来 $n$ 行，每行两个整数 $l,r$ 表示一次查询。
[输出格式]
共 $m$ 行，每行一个整数，表示对应的答案。
[样例]
5 3
3 3 1 1 1
2 1 3 2 2
4 5 3 4 4
1 2
2 5
4 5
---
48
63
24
[数据范围与提示]
对于 $100\%$ 的数据，$1\le n\le 10^6$，$1\le m\le 5\times 10^6$，$1\le a_i,b_i,c_i\le n$，$1\le l\le r\le n$。

建议使用高效的输入输出方式。
```
## 原题笔误记录

输入格式原文写「接下来 $n$ 行，每行两个整数 $l,r$」，但按前文「$m$ 次查询」及样例（$n=5,m=3$，只给 3 行查询）应为 **$m$ 行**。实现按 $m$ 行读。
