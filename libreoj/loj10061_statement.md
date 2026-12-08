# 「一本通 2.4 练习 4」最短母串

- 题目页：https://loj.ac/p/10061
- 来源：LibreOJ #10061，**原题来自：HNOI 2006**
- API id = displayId = 10061（`getProblem` 返回的 `meta.id` 与 `meta.displayId` 一致）
- 题面获取：`POST https://api.loj.ac/api/problem/getProblem`
  body `{"id":10061,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
  （抓取时间 2026-12-06，样例取自 `samples[0]`）
- 标签：DP、状态压缩、AC 自动机、HNOI、早于 2000
- 限制：1000 ms / 512 MiB；普通标准输入输出（无 fileIo）；无 SPJ（最短长度下再按字典序取最小，输出确定）
- 提交状态核对：`querySubmission`（带 locale + takeCount）返回 `"submissions":[]` ⇒ 本题从未提交

---

## 题目描述

**原题来自：HNOI 2006**

给定 $n$ 个字符串 $S_1,S_2,\cdots ,S_n$，要求找到一个最短的字符串 $T$，使得这 $n$ 个字符串都是 $T$ 的子串。

## 输入格式

第一行是一个正整数 $n$，表示给定的字符串的个数；

以下的 $n$ 行，每行有一个全由大写字母组成的字符串。

## 输出格式

只有一行，为找到的最短的字符串 $T$。

在保证最短的前提下，如果有多个字符串都满足要求，那么必须输出按字典序排列的第一个。

## 样例

**样例 1 输入**

```
2
ABCD
BCDABC
```

**样例 1 输出**

```
ABCDABC
```

## 数据范围与提示

对于全部数据，$1\le n\le 12,1\le |S_i|\le 50$。
