# LOJ #2274 「JXOI2017」加法

> 题面来源：`POST https://api.loj.ac/api/problem/getProblem`（`{"id":2274,"localizedContentsOfLocale":"zh_CN","samples":true,"judgeInfo":true}`，2026-12-06 抓取，完整保留）。
>
> 核对：`displayId = 2274`，API `meta.id = 2274`（二者相同，非 408 号坑）。
> 统计（`loj_problems_index.json`，2026-12-03 抓取）：提交 **1381** / 通过 **490**，AC 率 **35.5%**（≥ 250，满足 366 号判据）。
> 标签：贪心、2017、二分、JXOI。类型 Traditional，`submittable = true`。
> judgeInfo：`timeLimit = 3000 ms`，`memoryLimit = 512 MiB`，`checker = lines`（非 SPJ，输出单整数/组）。
> 无文件 IO（`fileIo` 字段缺省 ⇒ 标准输入输出，385 号已查）。
> 原题：Luogu [P4064](https://www.luogu.com.cn/problem/P4064) / QOJ #1611 / BZOJ 5321。

## 题目描述

可怜有一个长度为 $n$ 的正整数序列 $A$ ,但是她觉得 $A$ 中的数字太小了,这让她很不开心。
于是她选择了 $m$ 个区间 $[l_i , r_i]$ 和两个正整数 $a$ , $k$ 。她打算从这 $m$ 个区间里选出**恰好** $k$ 个区间,并对每个区间执行一次区间加 $a$ 的操作。
(每个区间最多只能选择一次。)

对区间 $[l, r]$ 进行一次加 $a$ 操作可以定义为对于所有 $i \in [l, r]$ ,将 $A_i$ 变成 $A_i + a$ 。

现在可怜想要知道怎么选择区间才能让操作后的序列的最小值尽可能的大,即最大化 $\min \{ A_i \}$ 。

## 输入格式

第一行输入一个整数表示数据组数。
对于每组数据第一行输入四个整数 $n,m,k,a$ 。
第二行输入 $n$ 个整数描述序列 $A$ 。
接下来 $m$ 行每行两个整数 $l_i,r_i$ 描述每一个区间。数据保证所有区间两两不同。

## 输出格式

对于每组数据输出一个整数表示操作后序列最小值的最大值。

## 样例

### 样例 1 输入

```
1
3 3 2 1
1 3 2
1 1
1 3
3 3
```

### 样例 1 输出

```
3
```

样例解释：选择给区间 $[1, 1]$ 和 $[1, 3]$ 加 $1$ 。

## 数据范围与提示

官方题面只给出 $\sum n$、$\sum m$ 的档位表（下面照录）；完整限制（Luogu 原题/33OJ 镜像转述）为
$1 \le \sum n, \sum m \le 2\times 10^5$，$1 \le T \le 2\times 10^5$，$1 \le k \le m$，$1 \le a \le 100$，$1 \le A_i \le 10^8$。

| 测试点编号 | $\sum n$ | $\sum m$ |
|:-:|:-:|:-:|
| $1$ | $\leq 20$ | $\leq 20$ |
| $2$ | $\leq 20$ | $\leq 20$ |
| $3$ | $\leq 2000$ | $\leq 2000$ |
| $4$ | $\leq 2000$ | $\leq 2000$ |
| $5$ | $\leq 2000$ | $\leq 2000$ |
| $6$ | $\leq 2000$ | $\leq 2000$ |
| $7$ | $\leq 2 \times 10^5$ | $\leq 2 \times 10^5$ |
| $8$ | $\leq 2 \times 10^5$ | $\leq 2 \times 10^5$ |
| $9$ | $\leq 2 \times 10^5$ | $\leq 2 \times 10^5$ |
| $10$ | $\leq 2 \times 10^5$ | $\leq 2 \times 10^5$ |

## 子任务覆盖表

| 子任务 | 规模 | 本解法的处理 | 复杂度/边界 |
|:-:|:-:|:-|:-|
| 1–2 | $\sum n,\sum m \le 20$ | 同一套二分+贪心（对拍用枚举 $\binom{m}{k}$ 暴力验证） | 无特殊分支 |
| 3–6 | $\sum n,\sum m \le 2000$ | 同上；单次 check $O(n+m)$，二分 $O(\log(a k))$ | 无特殊分支 |
| 7–10 | $\sum n,\sum m \le 2\times 10^5$ | 桶维护可用区间的最大右端点（替代堆），单次 check $O(n+m)$ | 总时间 $O((n+m)\log(ak+1))$，$ak \le 100 \times 2\times10^5 = 2\times10^7$ ⇒ ≤ 25 轮 |
| 边界 | $n=1$ / $k=m$ / $k=1$ / $l=r$ / 全部区间相同（题面保证两两不同，但解不依赖） / 多组 $T$ 很大 | 均按一般路径处理；$k=0$ 非输入范围（$k\ge1$），代码仍安全输出 $\min A$ | `long long` 累计 $\min A + a k \le 10^8 + 2\times10^7$ |

## 已做/禁做核对

- `grep -qx "2274" 已完成题号-API-1206.txt` ⇒ 未做；`work/easy/loj-2274.cpp` 原先不存在（无旧稿）。
- `querySubmission(problemId=2274, submitter=Andrew_Oscar)` ⇒ `{"submissions":[]}`，本账号从未提交过该题。
- 不在禁做清单（#10093/#10104/#10038），不在最近 60 分钟 AC 列表。
