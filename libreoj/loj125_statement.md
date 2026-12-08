# LOJ #125 除数函数求和 2

- 来源：<https://loj.ac/p/125>
- 抓取方式：`https://api.loj.ac/api/problem/getProblem` POST（匿名，无需登录；LOJ 是 SPA，curl 首页拿不到正文）
- 抓取时间：2026-12-04
- 题目类型：Traditional；评测：2000 ms / 256 MiB，checker = lines（区分大小写），submittable = true
- 标签：模板 / 数学 / 数论
- 题号：displayId 125，ownerId 1734，locales = [zh_CN]

---

## 题目描述

求 $\sum_{i = 1} ^ n 2\sigma_2(i)+3\sigma_1(i)+5\sigma_0(i)$ 对 $998244353$ 取模。

其中，$\sigma_k(i)=\sum_{d|i} d^k$。

## 输入格式

一行一个正整数 $n$。

## 输出格式

一行一个正整数表示答案对 $998244353$ 取模的结果。

## 数据范围与提示

对于 $100\%$ 的数据，$n \le {10} ^ 9$ 。

---

## 官方样例（共 3 组，来自 API 的 `samples` 字段原文）

### 样例 1

输入
```
2
```

输出
```
39
```

### 样例 2

输入
```
10
```

输出
```
1334
```

### 样例 3

输入
```
1000000
```

输出
```
620771835
```

---

## 评测子任务原文（judgeInfo.subtasks）

单个子任务，`scoringType = Sum`，points = 100，共 20 个测试点：

| 子任务 | 类型 | 分值 | 测试点 |
|---|---|---|---|
| 1 | Sum | 100 | `0.in/0.out` … `19.in/19.out`（共 20 个） |

`runSamples = true`（样例会跑）。没有分档部分分结构 —— 唯一边界是 $n \le 10^9$。

---

## 原始 JSON 备份

完整原始返回已保存在 `/tmp/loj_stmt/125.json`（2647 B），可随时复核字段。
