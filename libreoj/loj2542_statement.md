# LOJ-2542 「PKUWC2018」随机游走

## 选题信息

| 项 | 值 |
|---|---|
| displayId | **2542** |
| API id | **2542**（`getProblem` 回包 `meta.id == meta.displayId == 2542`，判据 367 无陷阱） |
| 标题 | 「PKUWC2018」随机游走 |
| 统计（live 2026-12-06） | **AC 975 / sub 1753 = 55.62%**（`queryProblemSet` 的 `meta.acceptedSubmissionCount / meta.submissionCount`；判据 366：sub=1753 ≥ 250 ✓） |
| 限制 | **1000 ms / 512 MiB**，type=Traditional，`submittable=true` |
| checker | `type=lines`，`caseSensitive=true`（行比较，整数逐行） |
| 文件 IO | `judgeInfo` **没有 `fileIo` 字段** ⇒ 标准 IO（判据 385/393 不触发） |
| tags | DP / 状态压缩 / 概率与期望 / 2018 |
| 本题状态 | **未做**（见下方三查） |

选题理由：答案有完整闭合推导（min-max 容斥把「访问完 S」化为 2^n 个「首次命中 T」的期望），
「首次命中」在树上用 a/b 系数 DP 一遍 O(n) 算出，最后一遍子集 zeta 变换让每个询问 O(k)；
全程只有模运算、无浮点、无几何/SPJ 风险；对拍口径完全客观——小 n 可用有理数高斯消元解同一个
线性方程组做**独立** oracle，大 n 的单点询问有已知闭式公式可交叉验证。

## 三查（判据 381/384/387/404）

```text
① grep -qx "2542" 已完成题号-API-1206.txt
   -> rc=1，未命中，未做（677 条已做集合里没有 2542）
② test -f work/easy/loj-2542.cpp
   -> 开工前不存在（无旧稿）；现在存在的文件是本轮新写的交付物
③ curl -sS --noproxy '*' -X POST https://api.loj.ac/api/submission/querySubmission \
     -H 'Content-Type: application/json' \
     -d '{"problemId":2542,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":5}'
   -> {"submissions":[],"progressSubscriptionKey":null,"hasSmallerId":false,"hasLargerId":false}
      （Andrew_Oscar 从未提交过本题）
④ POST /api/problem/getProblem {"id":2542,"judgeInfo":true,"localizedContentsOfLocale":"zh_CN","samples":true}
   -> HTTP 200, meta.id=2542, meta.displayId=2542, submittable=true, judgeInfo 无 fileIo
```

## 历史提交（判据 399，2026-12-06 拉取的最近 10 条公开提交，时间为 UTC+8）

| 时间 | 结果 | 分数 | 耗时 | 内存 | 提交者 |
|---|---|---|---|---|---|
| 2026-10-28 10:17 | Accepted | 100 | **239 ms** | 2.6 MB | lesunhan2021 |
| 2026-10-28 10:11 | WrongAnswer | 10 | 239 ms | 2.6 MB | lesunhan2021 |
| 2026-10-26 17:17 | Accepted | 100 | **2061 ms** | 72.6 MB | keysky |
| 2026-10-26 14:40 | Accepted | 100 | **2169 ms** | 2.6 MB | zengmaoyuan |
| 2026-09-18 16:18 | Accepted | 100 | 418 ms | 1.5 MB | vjudge3 |
| 2026-09-18 16:17 | WrongAnswer | 10 | 15 ms | 0.4 MB | vjudge2 |
| 2026-09-18 16:15 | WrongAnswer | 10 | 15 ms | 0.4 MB | vjudge5 |
| 2026-09-02 16:16 | Accepted | 100 | 435 ms | 2.4 MB | vjudge1 |
| 2026-09-02 16:15 | Accepted | 100 | 425 ms | 2.5 MB | zhikang |
| 2026-08-20 10:24 | WrongAnswer | 80 | 1071 ms | 2.5 MB | danaqi |

结论：① 存在 2 s 级别的 Accepted，但最快 AC 239 ms，说明常规 O(2^n·n) 解可过，本稿压到
约 60 ms；② WA 全是 10 分/80 分的小分，典型挂点是「容斥符号错 / 起点已被访问没处理 /
集合 S 含起点时算错」，本稿对这三类各做了定向变异测试。

## 题目描述

给定一棵 $n$ 个结点的树，你从点 $x$ 出发，每次等概率随机选择一条与所在点相邻的边走过去。

有 $Q$ 次询问，每次询问给定一个集合 $S$，求如果从 $x$ 出发一直随机游走，直到点集 $S$ 中所有点都至少经过一次的话，期望游走几步。

特别地，点 $x$（即起点）视为一开始就被经过了一次。

答案对 $998244353$ 取模。

## 输入格式

第一行三个正整数 $n,Q,x$。

接下来 $n-1$ 行，每行两个正整数 $(u,v)$ 描述一条树边。

接下来 $Q$ 行，每行第一个数 $k$ 表示集合大小，接下来 $k$ 个互不相同的数表示集合 $S$。

## 输出格式

输出 $Q$ 行，每行一个非负整数表示答案。

## 样例

输入：
```text
3 5 1
1 2
2 3
1 1
1 3
2 2 3
3 1 2 3
2 1 2
```

输出：
```text
0
4
4
4
1
```

## 数据范围与提示

- 对于 $20\%$ 的数据，$1\leq n,Q\leq 5$；
- 另有 $10\%$ 的数据，给定的树是一条链；
- 另有 $10\%$ 的数据，所有询问满足 $k=1$；
- 另有 $30\%$ 的数据，$1\leq n\leq 10$，$Q=1$；
- 对于 $100\%$ 的数据，$1\leq n\leq 18$，$1\leq Q\leq 5000$，$1\leq k\leq n$。

## 关键结论（完整推导见 loj-2542.cpp 顶部注释）

- **min-max 容斥**：对每个固定结果逐点成立
  $\max_{v\in S}a_v=\sum_{\emptyset\ne T\subseteq S}(-1)^{|T|+1}\min_{v\in T}a_v$，
  取期望后 $\text{ans}(S)=\sum_{\emptyset\ne T\subseteq S}(-1)^{|T|+1}f[T]$，
  其中 $f[T]$ 是从 $x$ 出发**首次命中** $T$ 中任一点的期望步数。有限状态不可约 Markov 链
  命中任何非空集几乎必然，期望有限，逐项取期望合法。
- **树上单集期望的 a/b 系数 DP**：以 $x$ 为根，令 $g[u]=\mathbb E[$从 $u$ 首次命中 $T]$，
  $u\in T$ 时 $g[u]=0$，否则 $g[u]=1+\frac1{\deg u}\sum_{v\sim u}g[v]$。把子结点的线性形式
  $g[c]=a[c]g[u]+b[c]$ 代入得到
  $a[u]=\dfrac{1}{\deg u-\sum_c a[c]}$，$b[u]=\dfrac{\deg u+\sum_c b[c]}{\deg u-\sum_c a[c]}$，
  且 $f[T]=b[x]$。分母恒正：由归纳 $a[u]=1/\bigl(1+\sum_c(1-a[c])\bigr)\in(0,1]$。
- **一次询问的批量回答**：令 $h[T]=(-1)^{|T|+1}f[T]$，则 $\text{ans}(S)=\sum_{T\subseteq S}h[T]$，
  即 $h$ 的**子集 zeta 变换**在 $S$ 处的值。预处理 $O(2^n n)$ 后每个询问 $O(k)$；
  若按询问逐次枚举子集，最坏 $5000\cdot2^{18}\approx1.3\times10^9$，会超时。
- **实现上的转置**：按顶点（自底向上）而非按集合做 DP，把「同一个顶点的 2^n 个分母」一次性
  **批量求逆**（前缀积 + 1 次 modpow + 回代），全程序只需 $n$ 次模幂而不是 2.4M 次。
- 复杂度：$O(2^n\cdot n+Q)$ 时间，$O(2^n\cdot n)$ 空间（$n=18$ 时约 38 MB 表 + 工作数组）。

## 子任务覆盖表

| 数据类别（按题面分档） | 覆盖方式 | 本稿实测证据 |
|---|---|---|
| $n,Q\le5$（20%） | 一般解直接覆盖 | 精确 oracle 183 例全等（含 $n\le5$ 全部形状/根） |
| 链（10%） | 一般解直接覆盖 | 链 $n=1..18$ 全部/随机根；$n=18$ 首尾期望 $=(n-1)^2=289$ 对上 |
| 所有询问 $k=1$（10%） | 一般解直接覆盖 | $n=18$ 单点询问与闭式 $\sum_{\text{路径边}}(2s_e-1)$ 18/18 对上 |
| $n\le10,Q=1$（30%） | 一般解直接覆盖 | oracle 随机 $n\le7$ 全子集精确对拍 |
| $n\le18,Q\le5000$（100%） | 一般解直接覆盖 | $n=18,Q=5000$ 压力测试 60 ms / 44 MB，ASan+UBSan 干净 |

## 自造反例（语义陷阱，均与精确解核对）

| 反例（树 / 起点 / $S$） | 期望 | 为什么是坑 |
|---|---|---|
| 链 1-2-3，$x=1$，$S=\{2\}$ | 1 | 单点期望，作为对照 |
| 链 1-2-3，$x=1$，$S=\{3\}$ | 4 | 最远点单点期望，作为对照 |
| 链 1-2-3，$x=1$，$S=\{2,3\}$ | **4** | 恰等于 $S=\{3\}$：$f[\{2,3\}]=1$（第一步踏进 2 就命中），容斥 $1+4-1=4$。说明「每个点单独算再取 max / 求和」都不对 |
| 链 1-2-3，$x=1$，$S=\{1,3\}$ | 4 | 起点已访问：答案与 $S=\{3\}$ 相同；$f[T]$ 在 $T\ni x$ 时必须取 0 |
| 星形 $n=4$（心 1），$x=1$，$S=\{2\}$ | 5 | 单点期望，作为对照 |
| 星形 $n=4$，$x=1$，$S=\{2,3\}$ | **8** | $\ne\max(5,5)=5$，也 $\ne5+5=10$：多目标必须整体求 $f$，不能线性叠加 |
| $n=1$，$S=\{1\}$ | 0 | 边界：无需求逆（含根集合的 DP 已跳过），不会出现 $\deg=0$ 的除零 |

## 验证摘要

见 `loj2542_verify.md`：样例逐字符、183 例有理数精确对拍（负对照 0/708）、Monte-Carlo
5 例误差 < 0.11%、$n=18$ 单点闭式与 4 个任意询问的精确容斥对拍、ASan+UBSan 在 $n=18$
最坏点干净、8 组变异（6 被杀 + 2 等价并写明原理）。
