# LOJ-2502「NOIP2014」寻找道路

## 选题信息

| 项 | 值 |
|---|---|
| displayId | **2502** |
| API id | **2502**（`getProblem` 回包 `meta.id == meta.displayId == 2502`，判据 367 无陷阱） |
| 标题 | 「NOIP2014」寻找道路 |
| 统计（live 2026-12-06） | **AC 418 / sub 1024 = 40.82%**（`queryProblemSet` 的 `acceptedSubmissionCount / submissionCount`；判据 366：sub=1024 ≥ 250 ✓） |
| 限制 | **1000 ms / 128 MiB**，type=Traditional，`submittable=true` |
| checker | `lines`，`caseSensitive=true`（只输出一个整数，无 SPJ，判据 388 不触发） |
| 文件 IO | `judgeInfo` **没有 `fileIo` 字段** ⇒ 标准 IO（判据 385/393 不触发） |
| tags | 2014 / NOIP |
| 本题状态 | **未做**（见下方三查） |

选题理由：题意与判据都硬（重边、自环、终点无出边都有明文），解法可完整证明、无浮点、无取模、
无 SPJ、复杂度 O(n+m)；对拍用暴力枚举路径做 oracle 可 100% 判定，是最不容易“假 AC”的一类题。

## 三查（判据 381/384/387/404）

```text
① grep -x "2502" 已完成题号-API-1206.txt
   -> 未命中（rc=1），未做
② test -f work/easy/loj-2502.cpp
   -> 开工前不存在（无旧稿）；现在存在的文件是本轮新写的交付物
③ curl -sS --noproxy '*' -X POST https://api.loj.ac/api/submission/querySubmission \
     -H 'Content-Type: application/json' \
     -d '{"problemId":2502,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":5}'
   -> {"submissions":[],"progressSubscriptionKey":null,
       "hasSmallerId":false,"hasLargerId":false}
   对照：problemId=2732 同一接口 -> 1 条 Accepted 100
   （证明接口可用，空数组不是接口故障）
④ getProblem 查 submittable（判据 404：queryProblemSet 索引里没有这个字段）
   curl ... /api/problem/getProblem -d '{"id":2502,"localizedContentsOfLocale":"zh_CN",
        "samples":true,"judgeInfo":true}'
   -> "submittable": true；meta.id = meta.displayId = 2502
   注意：题面给的 {"id":..., "locale":"zh_CN"} 现在会被 400 拒绝
   （"property locale should not exist"，2026-12-06 live）；现行写法如上。
```

## 判据核对

- **判据 349（同名不同版本）**：全站 4342 条 title 里含「寻找道路」的仅 2502 一条；
  「NOIP2014」六道（2498 生活大爆炸版石头剪刀布 / 2499 联合权值 / 2500 飞扬的小鸟 /
  2501 无线网络发射器选址 / **2502 寻找道路** / 2503 解方程）各只有一道，无年份/版本变体。
- **判据 399（历史失败提交）**：`querySubmission(problemId=2502)` 最近 20 条公开提交中
  4 条 Accepted 100（ansSize 900–1424 B，timeUsed 49–114 ms），其余为 0 ms 的
  WA/CE（ansSize 1.1–1.6 KB、mem 0——判题侧未真正运行的历史脏记录，不是题面坑）。
  Accepted 代码量级与 `O(n+m)` BFS 相符，说明没有隐藏输出格式坑。
- **判据 398（并行代理）**：本刻另一代理 `auto-loj-dy` 已占 **2118**（HEOI2015 兔子与樱花），
  本稿不碰。主选 **2502**；备选（live sub 数）：
  **2728**「JOI 2015 Final」城墙 sub=281（AC 163，58.0%）/
  **10192**「一本通 5.6 练习 5」锯木厂选址 sub=1102（AC 310）/ 
  **6008**「网络流 24 题」餐巾计划 sub=3537（AC 1290）。

## 题面（存档）

### 题目描述

在有向图 $G$ 中，每条边的长度均为 $1$，现给定起点和终点，请你在图中找一条从起点到终点的路径，
该路径满足以下条件：

1. 路径上的所有点的出边所指向的点都直接或间接与终点连通。
2. 在满足条件 1 的情况下使路径最短。

注意：图 $G$ 中可能存在重边和自环，题目保证终点没有出边。

请你输出符合条件的路径的长度。

### 输入格式

第一行有两个用一个空格隔开的整数 $n$ 和 $m$，表示图有 $n$ 个点和 $m$ 条边。

接下来的 $m$ 行每行 $2$ 个整数 $x, y$，之间用一个空格隔开，表示有一条边从点 $x$ 指向点 $y$。

最后一行有两个用一个空格隔开的整数 $s, t$，表示起点为 $s$，终点为 $t$。

### 输出格式

输出只有一行，包含一个整数，表示满足题目描述的最短路径的长度。如果这样的路径不存在，输出 $-1$。

### 样例 1

```text
输入：
3 2
1 2
2 1
1 3
输出：
-1
```

### 样例 2

```text
输入：
6 6
1 2
1 3
2 6
2 5
4 5
3 4
1 5
输出：
3
```

### 数据范围与提示

- 对于 $30\%$ 的数据，$0<n\le 10$，$0<m\le 20$；
- 对于 $60\%$ 的数据，$0<n\le 100$，$0<m\le 2000$；
- 对于 $100\%$ 的数据，$0<n\le 10000$，$0<m\le 200000$，$0<x,y,s,t\le n$，$x,s\ne t$。

## 子任务覆盖表（判据 3）

`judgeInfo.subtasks` 只有一组：`scoringType=Sum`，100 分，10 个测试点（road1..road10），
每个 10 分；`runSamples=true`。题面里的 30%/60% 是同一组内的数据规模，**不是独立记分组**。

| 记分组 | 分值 | 测试点数 | 规模 | 本解覆盖 |
|---|---|---|---|---|
| 唯一组 | 100 | 10 | $n\le10^4$，$m\le2\cdot10^5$ | O(n+m) BFS，与规模无关，全覆盖 |

算法对 30%/60%/100% 三档是同一套代码同一复杂度，不存在“只过小数据”的子任务缺口；
重边、自环、终点无出边、s 不可达均为 O(n+m) 内自然处理。

## 算法

1. 建反图，从 $t$ 反向 BFS 求 `canReach[v]`（v 能否走到 t）。
2. `good[u] = canReach[u] && 所有 u 的出边指向的 v 都满足 canReach[v]`。
3. 若 `!good[s]` 输出 -1；否则在只含 good 点的导出子图上从 s BFS，输出 `dist[t]`（不可达为 -1）。

**引理 1** 反向 BFS 正确刻画 canReach。
**引理 2** 一条 s→t 路径满足题意 ⟺ 路径上每个点都 good。
**定理** 答案 = good 导出子图上 s→t 的最短路边数（单位边权 ⇒ BFS 最优）；s 不 good 时无解。
完整证明写在 `work/easy/loj-2502.cpp` 头部注释（规则 4）。

复杂度：时间 O(n+m)，空间 O(n+m)。

## 自造反例（判据 11）

```text
c1（关键语义坑：路径存在但中间点指向死点，必须 -1）
4 4
1 2
2 3
3 3
2 4
1 4
-> -1（只按“能否到达 t”删点会错答 2）

c2（起点本身指向死点，必须 -1）
4 4
1 2
2 4
1 3
3 3
1 4
-> -1
```

## 自检记录

- 样例：样例 1 -> `-1`，样例 2 -> `3`（与官方一致）。
- 对拍（判据 8/16）：4000 组随机小图（n≤8、m≤18，允许重边/自环、强制 t 无出边）
  与独立暴力 oracle（逐点 DFS 求 reach + 枚举所有简单路径）**0 不一致**；
  400 组中等图（n≤40、m≤150）与独立 Python 实现 **0 不一致**。
- 变异按组（判据 8/9）：A 组（去掉“出边可达”过滤，M1/M2）被 c1/c2 直接抓死，
  随机 1500 组命中 125 组；B 组（BFS 不限制只走 good 点，M3）被 c1 抓死，随机命中 26 组。
  正确解在同一批随机数据上 0 不一致（负对照）。
- ASan+UBSan（判据 12）：`-fsanitize=address,undefined` 在 n=10000、m≈2e5 的最大图
  （big1 链+随机边、big2 200000 条重边）与全部手造例上跑通，无任何 sanitizer 报错。
- 最大规模性能：big1（199978 边）0.01 s；big2（200000 重边）0.00 s（限 1 s）。

## 交付文件

- 源码：`work/easy/loj-2502.cpp`（纯 ASCII，6451 B）
- 题面存档：`work/easy/loj2502_statement.md`（本文件）
