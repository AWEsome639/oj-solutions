# LibreOJ #6564 最长公共子序列

- 题目页：<https://loj.ac/p/6564>
- 标签：DP、bitset
- 统计（索引 2026-12-06）：sub=1529，ac=410（AC 率 26.8%）；时限 1000 ms，内存 1024 MiB，checker=lines
- 子任务：50 分（n,m ≤ 5000，36 个测试点）+ 50 分（无特殊限制，63 个测试点）
- 题面来源：`POST https://api.loj.ac/api/problem/getProblem`，
  body `{"id":6564,"localizedContentsOfLocale":"zh_CN","samples":true,"judgeInfo":true}`，原样转录（未改写）。

# LOJ-6564 最长公共子序列

type=Traditional  isPublic=True  subs=?
timeLimit=1000 ms  memoryLimit=1024 MiB  checker={'type': 'lines', 'caseSensitive': True}  submittable=True
tags: DP, bitset

## 

对于两个给定的序列，请求出它们的最长公共子序列长度。

一个序列的子序列定义为能通过删除一部分元素，保留剩下的元素相对顺序不变而得到的序列。

## 

第一行两个整数 $n,m$，表示两个序列的长度。

第二行 $n$ 个整数 $a_1,a_2, \ldots ,a_n$，表示第一个序列。

第二行 $m$ 个整数 $b_1,b_2, \ldots ,b_m$，表示第二个序列。

## 

输出两个序列的最长公共子序列长度。

## 



## 

本题共有两个子任务。

对于所有数据，$1 \leq n,m,a_i,b_i \leq 70000$。

Subtask 1（50分）：$n,m \leq 5000$。

Subtask 2（50分）：无特殊限制。

数据是瞎随机的，可能挺弱的，欢迎hack。

## 官方样例（共 1 组）

### 样例 1 输入
```
4 5
1 2 4 5
4 1 3 3 2
```

### 样例 1 输出
```
2
```
