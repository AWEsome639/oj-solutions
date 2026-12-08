# 「PA 2021」Od deski do deski

- LOJ displayId: 3600 ｜ API meta.id: 41613 ｜ 来源: PA 2021 Runda 1, `odd`
- 采集方式: `POST https://api.loj.ac/api/problem/getProblem` body `{"id":41613,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`（URL 号 3600 ≠ API id，已按 queryProblemSet 反查）

## 题目描述

**题目译自 [PA 2021](https://sio2.mimuw.edu.pl/c/pa-2021-1/dashboard/) Runda 1 [Od deski do deski](https://sio2.mimuw.edu.pl/c/pa-2021-1/p/odd)**

给定 $n, m$，求满足以下限制的长度为 $n$ 的序列数目：
1. 每个元素在 $[1, m]$ 之间；
2. 一次操作定义为删除一个长度至少为 $2$ 且区间两端相等的区间，该序列需要在若干次操作内被删空。

答案对 $10 ^ 9 + 7$ 取模。

## 输入格式

第一行包含两个正整数 $n$，$m$。

## 输出格式

输出一个整数，表示答案对 $10 ^ 9 + 7$ 取模后的结果。

## 样例

合法序列有：\
$[1, 1, 1, 1]$\
$[1, 1, 2, 1]$\
$[1, 2, 1, 1]$\
$[1, 1, 2, 2]$\
$[1, 2, 1, 1]$\
$[1, 2, 2, 1]$\
$[2, 1, 1, 2]$\
$[2, 1, 2, 2]$\
$[2, 2, 1, 1]$\
$[2, 2, 1, 2]$\
$[2, 2, 2, 2]$

## 数据范围与提示

$1 \leq n \leq 3000$, $1 \leq m \leq 10 ^ 9$

## 样例（API samples 原文）

```
输入:
4 2
输出:
10
```

## 数据范围与模数

- $1 \leq n \leq 3000$，$1 \leq m \leq 10^9$
- 答案对 $10^9+7$ 取模
- 无子任务/部分分数据（LOJ 只给整体范围）

## 落盘备注

- 官方样例说明里 `$[1,2,1,1]$` 出现了两次，是官方题面的重复笔误；去重后恰为 10 个，与 `outputData = 10` 一致。
- 题面 `sampleId 0` 的 text 只给解释，真正的输入/输出取 `samples[0]`：`4 2` / `10`。
