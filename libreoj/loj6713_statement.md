# 「EC Final 2019」狄利克雷 k 次根 加强版

- 来源：LibreOJ #6713（题目页 https://loj.ac/p/6713）
- 获取方式：`POST https://api.loj.ac/api/problem/getProblem`，body `{"id":6713,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
- API 返回 `meta.id = 6713`，`meta.displayId = 6713`，`localizedContentsOfLocale.title = 「EC Final 2019」狄利克雷 k 次根 加强版`（**已核对标题与题号一致**，无需 `queryProblemSet` 反查）
- `meta.type = Traditional`，`meta.publicTime = 2020-01-10T13:44:22.000Z`，`meta.isPublic = true`
- 标签（`tagsOfAllLocales`）：数论 Number Theory / 生成函数·母函数 Generating Function / 2019 / EC Final
- 落盘时间：2026-12-05（原始 JSON 另存 `loj6713_api.json`）

## 题目描述

题面参考 [EC-Final 2019 C. Dirichlet $k$-th root](https://qoj.ac/problem/5040)。

**请注意，唯一的不同为数据范围。**

定义两个函数 $f, g: \{1, 2, \dots, n\} \rightarrow \mathbb Z$ 的狄利克雷卷积 $f * g$ 为：

$$
(f * g)(n) = \sum_{d | n} f(d)g\left(\frac nd\right)
$$

我们定义 $g = f^k$ 即 $k$ 次幂为：

$$
f^{k}=\underbrace {f * \dots * f} _{k~{\textrm {个}}}
$$

在本题中，我们想要解决这个问题的逆问题：给你 $g$ 和 $k$，你需要找到一个函数 $f$ 使得 $g = f^k$。

另外，保证 $g(1)=1$，你需要保证 $f(1)=1$。所有的运算在 $\mathbb F_p$ 上进行，其中 $p = 998244353$，这意味着狄利克雷卷积为 $(f*g)(n) = \left(\sum_{d|n} f(d)g\left(\frac nd\right)\right) \bmod p$。

## 输入格式

第一行输入两个正整数 $n, k$。

第二行输入 $n$ 个整数，$g(1), g(2), \dots, g(n)$，保证 $0\le g(i) < 998244353, g(1) = 1$。

## 输出格式

如果无解，输出 $-1$。

否则，一行输出 $n$ 个整数 $f(1), f(2), \dots, f(n)$，要求 $0\le f(i) < 998244353, f(1)=1$，如果有多个解，你只需要输出任意一个。

## 数据范围与提示

对于 $50\%$ 的数据，保证 $n\le 10^5$。

对于 $100\%$ 的数据，保证 $2\le n\le 10^6, 1\le k < 998244353$。

（模数固定 $p = 998244353 = 119 \cdot 2^{23} + 1$，是质数。）

## 样例

### 样例 1

输入：

```
5 2
1 8 4 26 6
```

输出：

```
1 4 2 5 3
```

手工验证：$f=(1,4,2,5,3)$，
$f*f$ 在 $1..5$ 上的值为 $1,\ 2\cdot4=8,\ 2\cdot2=4,\ 1\cdot5+4\cdot4+5\cdot1=26,\ 2\cdot3=6$，与 $g$ 一致。

## 数据范围与子任务拆解（用于覆盖表）

| 子任务 | 约束 | 说明 |
|---|---|---|
| 1 | $n\le 10^5$ | 50% 档，$O(n\log n\log\log n)$ 的 log/exp 足够 |
| 2 | $2\le n\le 10^6$ | 100% 档，加强版的关键：$n$ 从 $10^5$ 抬到 $10^6$ |
| 边界 | $n=1$（题面未给，防御性处理）、$n=2$、$k=1$、$k=p-1$、$g(i)=0$ | 见自检 |

## 附：API 原始 JSON 关键字段

```json
{"meta":{"id":6713,"displayId":6713,"type":"Traditional","publicTime":"2020-01-10T13:44:22.000Z","isPublic":true,"ownerId":3532,"locales":["zh_CN"]},
 "localizedContentsOfLocale":{"locale":"zh_CN","title":"「EC Final 2019」狄利克雷 k 次根 加强版",
 "contentSections":[{"sectionTitle":"题目描述",...},{"sectionTitle":"输入格式",...},{"sectionTitle":"输出格式",...},{"sectionTitle":"样例",...},{"sectionTitle":"数据范围与提示",...}]},
 "samples":[{"inputData":"5 2\n1 8 4 26 6","outputData":"1 4 2 5 3"}]}
```

注：API 的 `contentSections` 里「样例」一节正文为空（LOJ 的样例走 `samples` 字段），因此样例取自 `samples` 字段；`samples` 只有 1 组，即上面的样例 1。
