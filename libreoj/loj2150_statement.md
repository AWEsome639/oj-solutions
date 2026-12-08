# LibreOJ #2150「SCOI2005」最大子矩阵

## 选题核查

| 项 | 值 |
|---|---|
| displayId | 2150 |
| API id | 2150（getProblem.meta.id 与 displayId 一致，无判据 408 错位） |
| 标题 | 「SCOI2005」最大子矩阵 |
| 提交数 / 通过数 | 456 / 192（2026-12-07 09:13 现查 queryProblemSet） |
| AC 率 | 42.1% |
| 标签 | DP、SCOI、2005 |
| 时限 / 内存 | 1000 ms / 256 MiB |
| checker | `lines`（caseSensitive=true） |
| 官方样例 | 有（getProblem `samples:true` 返回 1 组） |
| 子任务 | 无（`judgeInfo.subtasks = null`） |

判据 422 未做核查（选题前、定稿前各一次）：

```json
// POST /api/submission/querySubmission
// {"problemId":2150,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":5}
{"submissions":[],"progressSubscriptionKey":null,"hasSmallerId":false,"hasLargerId":false}
```

两次查询结果相同，确认未做过。

## 题目描述

这里有一个 $ n \cdot m $ 的矩阵，请你选出其中 $ k $ 个子矩阵，使得这个 $ k $ 个子矩阵分值之和最大。注意：选出的 $ k $ 个子矩阵不能相互重叠。

## 输入格式

第一行为 $ n, m, k $，接下来 $ n $ 行描述矩阵每行中的每个元素的分值（每个元素的分值的绝对值不超过 $ 32767 $）。

## 输出格式

只有一行为 $ k $ 个子矩阵分值之和最大为多少。

## 样例

输入：

```text
3 2 2
1 -3
2 3
-2 3
```

输出：

```text
9
```

## 数据范围与提示

$ 1 \le n \le 100, 1 \le m \le 2, 1 \le k \le 10 $

## 子任务覆盖表

本题无子任务（judgeInfo.subtasks = null），整题单档评测。自测对以下维度做了覆盖：

| 维度 | 取值 | 覆盖方式 |
|---|---|---|
| m | 1, 2 | 分支各自单独 DP；两分支均有对拍与端点测试 |
| k | 1 … n·m | 端点测试覆盖 k=1 与 k=n·m；随机对拍覆盖全区间 |
| 元素符号 | 全正、全负、全零、正负混合 | 闭合公式端点 + 随机对拍 |
| n 规模 | 1 … 100 | 小规模暴力对拍；n=100 做 ASan/UBSan |
| 值域边界 | ±32767 | 端点测试与 sanitizer 最大规模测试 |

## 官方样例说明

样例最优解：取 $(1,1),(2,1)$ 两格的 $1\times 2$ 竖条（分值 3）与
$(2,2),(3,2)$ 两格的竖条（分值 6），合计 9。
