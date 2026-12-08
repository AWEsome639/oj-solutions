# LibreOJ #2164 「POI2011 R2」气温 Temperature

## 选题核查

| 项 | 值 |
|---|---|
| displayId | 2164 |
| API id | 2164（`getProblem.meta.id` 与 `displayId` 一致，无判据 408 错位） |
| 标题 | 「POI2011 R2」气温 Temperature |
| 提交数 / 通过数 | 535 / 182（2026-12-07 09:23 现查 `queryProblemSet`） |
| AC 率 | 34.0% |
| 标签 | 数据结构、RMQ、POI、2011、滑动窗口 |
| 时限 / 内存 | 400 ms / 32 MiB |
| checker | `lines`（caseSensitive = true） |
| 官方样例 | 有（`samples:true` 返回 1 组） |
| 子任务 | 无（`judgeInfo.subtasks = null`） |

判据 422 未做核查执行两次（选题前 2026-12-07 09:23:27、定稿前 09:27:29）：

```json
// POST /api/submission/querySubmission
// {"problemId":2164,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":5}
{"submissions":[],"progressSubscriptionKey":null,"hasSmallerId":false,"hasLargerId":false}
```

两次都返回空 `submissions`，确认此前没有提交记录；标题也已按 `getProblem` 核对，不是同名异题。

## 题目描述

**译自 POI 2011 Round 2. Day 2. B「[Temperature](https://szkopul.edu.pl/problemset/problem/WePkBWRjS5vpsqQxi9TldHB1/site/?key=statement)」**

Byteotia 气象台（BIM）每天测量气温。整个测量过程都是自动化的，并且结果可以立即打印出来。但不幸的是，打印机的墨水早就干了……但在最近 Byteotia 气象协会（BOM）要求得到气温数据的时候，BIM 的职工才发现这个问题。

一名热心的实习生 Byteasar 拯救了这一天，因为他系统地记录了 BIM 大楼南北外墙上安装的两个家用酒精温度计报告的温度。几十年前，由多位 BIM 的职工确定，建筑物南壁上的温度计报告的温度绝不会低于实际温度，而建筑物北壁上的温度计所报告的温度绝不会高于实际温度。因此，即使不知道每天的确切温度是多少，但至少知道温度范围。

幸运的是对于在场的所有人（可能你和 Byteasar 没在现场），BOM 没要确切的温度数值。他们只想知道气温不下降的最长时间（即，对于一段连续记录的气温，这一天的气温不低于前一天的）。实际上，BIM 里的老员工十分清楚 BOM 想让这段时间越长越好。为了掩饰打印机没墨的疏忽，他坚持让 Byteasar 求出气温最长**可能**不降的时间。这个任务不太是 Byteasar 实习期要做的，他确实也不知道怎么解决。他请你帮他写个程序求出这个最长时间。

## 输入格式

第一行包含一个整数 $n$，表示 Byteasar 记录了 $n$ 天的气温；

接下来 $n$ 行，每行表示一天的气温，包含两个整数 $x,y$，分别表示每天可能的最低气温和最高气温。

## 输出格式

输出一行一个整数，表示气温最长可能不降的时间（单位：天）。

## 样例图示

![](https://szkopul.edu.pl/problemset/problem/WePkBWRjS5vpsqQxi9TldHB1/site/images/OI18/tem.gif)

## 数据范围与提示

对于全部数据，$1\le n\le 10^6,-10^9\le x\le y\le 10^9$。

对于 $50$ 分的数据，$-50\le x\le y\le 50$。

Task author: Jacek Tomasiewicz.

## 官方样例（逐字）

输入（`getProblem.samples[0].inputData`，逐字符如下）：

```text
6
6 10
1 5
4 8
2 5
6 8
3 5
```

输出（`getProblem.samples[0].outputData`）：

```text
4
```

本地程序输出为 `4\n`；`lines` checker 忽略行尾换行，与期望等价。

## 子任务覆盖表

本题没有子任务（`judgeInfo.subtasks = null`），整题单档评测。自测覆盖如下：

| 维度 | 取值 | 覆盖方式 |
|---|---|---|
| n | 1、2、5、150、10^6 | 端点测试、随机对拍、sanitizer 最大规模 |
| 区间形态 | x = y、x < y、宽区间 | 生成器 5 种模式 + 自造反例 |
| 值域 | -10^9、0、10^9 | 自造反例、最大 n 输入 |
| 窗口收缩 | 单次弹出、连续多次弹出 | 自造反例与变异测试 |
| 答案 | 1、中间值、n | 端点测试与随机对拍 |

## 解法摘要

对固定区间 `[l,r]`，存在不降温度序列当且仅当
`max(x_l,...,x_i) <= y_i` 对每个 `i` 成立（贪心取每一天的最小可行温度）。
右端点右移时旧约束不变，只有新约束 `max(x_l,...,x_r) <= y_r` 可能失败；
失败时把 `l` 移到窗口内最右边一个 `x > y_r` 的位置之后。用单调队列维护窗口
最大值，每个下标进出队各一次。时间 O(n)，空间 O(n)。

推导与证明见 `loj-2164.cpp` 文件头注释。
