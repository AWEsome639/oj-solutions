# LibreOJ #10222 「一本通 6.5 例 4」佳佳的 Fibonacci

- 来源：LibreOJ / 一本通 6.5 例 4
- 题目页：https://loj.ac/p/10222
- 抓取方式：`POST https://api.loj.ac/api/problem/getProblem`（body: `{"id":10222,"localizedContentsOfLocale":"zh_CN","samples":true,"tagsOfLocale":"zh_CN","judgeInfo":true}`），抓取时间 2026-12-04
- 元信息：type=Traditional，isPublic=true，submittable=true
- 限制：timeLimit=1000 ms，memoryLimit=512 MiB，checker=`lines`（caseSensitive=true）
- 标签：数学、矩阵
- 提交数：779 AC / 1686 提交（题面侧栏统计，抓取时刻）

---

## 题目描述

佳佳对数学，尤其对数列十分感兴趣。在研究完 Fibonacci 数列后，他创造出许多稀奇古怪的数列。例如用 $S(n)$ 表示 Fibonacci 前 $n$ 项和 $\bmod m$ 的值，即 $S(n)=(F_1+F_2+...+F_n)\bmod m$，其中 $F_1=F_2=1, F_i=F_{i-1}+F_{i-2}$。可这对佳佳来说还是小菜一碟。

终于，她找到了一个自己解决不了的问题。用 $T(n)=(F_1+2F_2+3F_3+...+nF_n)\bmod m$ 表示 Fibonacci 数列前 $n$ 项变形后的和 $\bmod m$ 的值。

现在佳佳告诉你了一个 $n$ 和 $m$，请求出 $T(n)$ 的值。

## 输入格式

输入数据包括一行，两个用空格隔开的整数 $n,m$。

## 输出格式

仅一行，$T(n)$ 的值。

## 样例

$T(5)=(1+2\times 1+3\times 2+4\times 3+5\times 5)\bmod 5=1$

### 样例 1 输入

```
5 5
```

### 样例 1 输出

```
1
```

## 数据范围与提示

对于 $30\%$ 的数据，$1\le n \le 1000$；

对于 $60\%$ 的数据，$1\le m \le 1000$；

对于 $100\%$ 的数据，$1\le n,m \le 2^{31}-1$。

---

## 附：官方 API 原始内容章节（原文，未改动）

- 题目描述 / 输入格式 / 输出格式 / 样例 / 数据范围与提示 五节，正文同上。
- 样例组数：1 组，`inputData = "5 5"`，`outputData = "1"`。
- `judgeInfo.subtasks = null`（平台未下发子任务表，仅有上述百分比档位）。
