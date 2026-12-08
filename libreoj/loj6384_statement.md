# LOJ #6384「是男人就过8题——Pony.ai」SignLocation

- 题面来源：`POST https://api.loj.ac/api/problem/getProblem`（body 含 `samples: true`）
- API 核对：`meta.id = 6384`，`meta.displayId = 6384`，`meta.locales = ["zh_CN"]`
- **title = 「是男人就过8题——Pony.ai」SignLocation** ✅ 与要求一致（不是张冠李戴）
- 题目类型：`Traditional`，公开，`publicTime = 2018-05-15T23:53:43Z`
- tags：空（`tagsOfAllLocales: []`）

## 题目描述

路上有 $n$ 个车站，分别位于 $x_1$ ... $x_n$ ($x_1 < x_2 <$ ... $< x_n$) 处。

你的任务是选 $k$ 个放标志的地方 (标志的位置不局限于车站，也可以在其它地方) 。 令 $c(i,j)$ 表示第 $i$ 个站与第 $i$ 个和第 $j$ 个站之间离第 $i$ 个站最近的标记的距离，如果两个站直接没有标记，则 $c(i,j) = |x_i - x_j|$ ，则你需要合理选择标志的位置以最小化 $\sum_{i \neq j} c(i,j)$ 的值。

## 输入格式

输入包含多组测试数据，每组以两个整数 $n$ 和 $k$ 开始。

接下来的一行包含 $n$ 个整数  $x_1, \dots , x_n$ 。

## 输出格式

对于每个测试数据，输出一个整数，代表 $\sum_{i \neq j} c(i,j)$ 的最小值。

## 样例

输入：

```
4 0
1 2 3 4
4 1
1 2 3 4
```

输出：

```
20
11
```

（samples[0]：`{"inputData":"4 0\n1 2 3 4\n4 1\n1 2 3 4","outputData":"20\n11"}`）

## 数据范围与提示

对于 $100\%$ 的数据， $0 \leq k \leq 200, 2 \leq n \leq 10000 , 0 \leq x_1 < x_2 < \ldots < x_n \leq 10^7$ 。

特别鸣谢楼天城和吉如一提供试题，数据。

## 多组数据的读入约定

- 题面明确「输入包含多组测试数据」，未给组数 ⇒ 按 **until EOF** 读入（`while (scanf("%d %d",&n,&k)==2)`）。
- 每组：一行 `n k`，下一行 `n` 个严格递增整数。
- 无模数（输出为精确整数值）。

## 数据范围要点（用于覆盖表）

| 维度 | 界 |
|---|---|
| $n$ | $2 \le n \le 10000$ |
| $k$ | $0 \le k \le 200$（**注意 $k$ 可以大于 $n$**，题面未约束 $k \le n$） |
| $x_i$ | $0 \le x_1 < x_2 < \dots < x_n \le 10^7$（严格递增，可含 $x_1 = 0$） |
| 答案量级 | $\sum_{i\neq j}|x_i-x_j| \le n^2 \cdot 10^7 = 10^{15}$ ⇒ 必须 **long long** |
| 组数 | 未给，按 EOF 读 |
