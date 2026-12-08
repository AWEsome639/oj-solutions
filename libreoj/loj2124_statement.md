# LOJ 2124 「HAOI2015」树上染色

> 题面逐字取自 `api/problem/getProblem`（2026-12-06 抓取，`localizedContentsOfLocale=zh_CN`）。
> ⛔ 仅离线写题，未提交。

## 题目描述

有一棵点数为 $N$ 的树，树边有边权。给你一个在 $0 \sim N$ 之内的正整数 $K$，你要在这棵树中选择 $K$ 个点，将其染成黑色，并将其他的 $N-K$ 个点染成白色。将所有点染色后，你会获得黑点两两之间的距离加上白点两两之间距离的和的收益。

问收益最大值是多少。

## 输入格式

第一行两个整数 $N,K$。
接下来 $N-1$ 行每行三个正整数 $\text{fr}, \text{to} , \text{dis}$，表示该树中存在一条长度为 $\text{dis}$ 的边 $(\text{fr},\text{to})$。
输入保证所有点之间是联通的。

## 输出格式

输出一个正整数，表示收益的最大值。

## 样例

将点 $1,2$ 染黑就能获得最大收益。

### 样例 1 输入

```
5 2
1 2 3
1 5 1
2 3 1
2 4 2
```

### 样例 1 输出

```
17
```

## 数据范围与提示

$N \leq 2000, \ 0 \leq K \leq N$

---

## 判题信息（judgeInfo 实测，判据 407：带 `judgeInfo:true`、不带 `locale`）

| 项 | 值 |
|---|---|
| 时限 | 1000 ms |
| 空间 | 256 MiB |
| checker | `{"type":"lines","caseSensitive":true}`（逐行比对，区分大小写） |
| fileIo | **无** `fileIoInputFilename` / `fileIoOutputFilename` 字段 ⇒ 标准 IO，**不加 freopen**（判据 385/393 不触发） |
| subtasks | `null` ⇒ 传统题全有全无，无分包；没有「子任务覆盖表」需要对齐，整题 AC 才 100 分 |
| submittable | `true` |
| submissionCount / acceptedSubmissionCount | **1029 / 441**（AC 率 **42.86 %**，判据 366 要求 sub ≥ 250 ✔） |

## 判据 349（同名不同版本）核对

对 2026-12-06 的 `queryProblemset` 全库快照（4442 条）做标题检索：

- `树上染色` 全库**仅 1 条**：`displayId=2124`、`id=2124`、title=`「HAOI2015」树上染色`。
- `HAOI2015` 系列共 5 条：2124 树上染色 / 2125 树上操作 / 2126 数组游戏 / 2127 按位或 / 2128 数字串拆分，
  均为不同题，**不存在同名不同年份/不同版本的第二份数据**。
- `getProblem` 回包 `meta.id == meta.displayId == 2124` ⇒ 判据 367（displayId ≠ API id）**本题目不触发**。

## 判据 366 / 已做集合核对

```
grep -qx 2124 已完成题号-API-1206.txt   -> 退出码 1（未做）
test -f work/easy/loj-2124.cpp          -> 写题前不存在（无旧稿）
API querySubmission{problemId:2124, submitter:Andrew_Oscar, takeCount:5} -> submissions: []
```

## 算法与复杂度

按边拆贡献 + 树形背包：

$$\text{ans}=\sum_{e=(par(v),v)} w_e\cdot\Big(b_v\,(K-b_v)+\big(sz_v-b_v\big)\big((N-K)-(sz_v-b_v)\big)\Big)$$

`dp[u][j]`＝子树 $u$ 内放 $j$ 个黑点时，子树内部所有边的贡献最大值；按 `min(K, sz)` 限界的背包合并，答案 `dp[1][K]`。

- 时间 $O(NK)\le O(N^2)$（$4\times10^6$ 级转移）
- 空间 $O\big(\sum_u \min(K,sz_u)\big)\le O(NK)$，实测最大 11.5 MiB
- $K=0$ / $K=N$ / $N=1$ 由同一公式自然退化覆盖，**无特判、无 clamp**

## 交付物

| 文件 | 说明 |
|---|---|
| `work/easy/loj-2124.cpp` | AC 解法（纯 ASCII、LF、无 TAB/BOM） |
| `work/easy/loj2124_statement.md` | 本文件（逐字题面 + 判题信息 + 覆盖/撞号核对） |
| `work/easy/loj2124_verify.py` | 一键复现全部自检（31 项） |
| `work/easy/loj2124_verify.md` / `.log` | 自检报告 / 实测日志 |
| `work/easy/loj2124_mutate.py` | 变异测试驱动（被 verify.py 调用；对拍 oracle / 可达性校验器源码内嵌在 verify.py） |
| `work/easy/loj2124_stress.py`、`loj2124_stress_med.py` | Python/C++ 暴力对拍脚本 |
