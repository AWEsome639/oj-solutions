# LibreOJ #6714 「Stupid Product」

- 题目页：<https://loj.ac/p/6714>
- 来源 API：`POST https://api.loj.ac/api/problem/getProblem`，body
  `{"id":6714,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
- 核验：`meta.id = 6714`，`meta.displayId = 6714`，`title = "Stupid Product"`（与题名一致，非 NO_SUCH_PROBLEM；URL 题号 = API id = 6714）
- 判题类型：Traditional；公开时间 2020-01-16；语言 zh_CN；owner 2729
- 模数：**998244353**
- 标签：数论 / 杜教筛

## 题目描述

我们定义一个长度为 $m$ 的正整数序列 $\{ a_{i} \}(\forall i, a_{i} > 1)$ 的权值为 $\prod_{i = 1} ^ {m} a_{i}$；特殊地，空序列的权值为 $1$。

记权值为 $x$ 的序列个数为 $f(x)$。

给定正整数 $n$，你需要求出 $f(x)$ 的前缀和对 $998244353$ 取模的结果，即 $\sum_{i = 1} ^ {n} f(i) \bmod 998244353$。

## 输入格式

一个正整数 $n$。

## 输出格式

一个整数表示 $f(x)$ 的前缀和对 $998244353$ 取模的结果。

## 样例

### 样例 1

```
10
```

```
19
```

### 样例 2

```
233333
```

```
608089621
```

## 数据范围与提示

**本题采用捆绑测试。**

| 子任务编号 | 分值 | $n$ |
| :------: | :--: | :--: |
| $1$ | $10$ | $\le 10 ^ {3}$ |
| $2$ | $30$ | $\le 10 ^ {6}$ |
| $3$ | $60$ | $\le 10 ^ {10}$ |

捆绑测试：各子任务取 min 计分，故必须 $n \le 10^{10}$ 全过才拿满分。

## 原始响应（留档）

`/Users/a0000/.dsh/oj/work/easy/loj6714_raw.json`（完整 JSON，含 `samples` 字段）
