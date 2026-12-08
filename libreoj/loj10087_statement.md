# LOJ-10087 「一本通 3.4 例 1」Intervals

- displayId: 10087 ｜ API id: 10087 ｜ type: Traditional ｜ isPublic: True
- 时间限制: 1000 ms ｜ 内存限制: 512 MiB ｜ checker: {"type": "lines", "caseSensitive": true}
- 标签: 差分约束系统
- 来源: LibreOJ 收录，《信息学奥赛一本通》3.4 章 例 1（差分约束章节）；原题 Southwestern Europe 2002，POJ 1201
- 抓取时间: 2026-12-06 01:09（匿名 getProblem，locale=zh_CN，samples=true，judgeInfo=true）

## 题目描述

**原题来自：Southwestern Europe 2002，题面可参考 [POJ 1201](http://poj.org/problem?id=1201)。**

给定 $n$ 个闭区间 $[a_i,b_i]$ 和 $n$ 个整数 $c_i$。你需要构造一个整数集合 $Z$，使得对于任意 $i\in [1,n]$，$Z$ 中满足 $a_i\le x\le b_i$ 的整数 $x$ 不少于 $c_i$ 个，求这样的整数集合 $Z$ 最少包含多少个数。

简而言之就是，从 $0\sim 5\times 10^4$ 中选出尽量少的整数，使每个区间 $[a_i,b_i]$ 内都有至少 $c_i$ 个数被选出。

## 输入格式

第一行一个整数 $n$，表示区间个数；

以下 $n$ 行每行描述这些区间，第 $i+1$ 行三个整数 $a_i,b_i,c_i$，由空格隔开。

## 输出格式

一行，输出满足要求的序列最少整数个数。

## 数据范围与提示

对于全部数据，$1\le n\le 5\times 10^4,0\le a_i\le b_i\le 5\times 10^4,1\le c_i\le b_i-a_i+1$。

## 官方样例（共 1 组）

### 样例 1 输入
```
5
3 7 3
8 10 3
6 8 1
1 3 1
10 11 1
```
### 样例 1 输出
```
6
```

## 评测配置（judgeInfo 原文摘要）

- runSamples: True ｜ subtasks: 1 组
- scoringType=GroupMin points=100 testcases=23（interval0.in … interval22.in）

## 逐子任务覆盖表

| 子任务 | 分值 | 用例数 | 覆盖策略 | 本地自检 |
|---|---|---|---|---|
| 1（唯一分组，GroupMin） | 100 | 23 | 坐标范围 0..5e4 全覆盖；区间按 b 升序处理；DSU 回溯取最右未选点 | 官方样例 + 自造反例 + 随机对拍 + ASan/UBSan 最大规模 |

> 说明：本题评测为「单组 GroupMin，23 个测试点，100 分」，没有按数据子集给分的子任务，因此上表只有一行；
> 不存在「小数据用暴力、大数据用正解」的混合写法，全数据同一份贪心 + DSU 代码。

