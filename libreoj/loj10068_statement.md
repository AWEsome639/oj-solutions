# LOJ-10068「一本通 3.1 练习 3」秘密的牛奶运输

- displayId = API id = **10068**（`getProblem` 回包 `meta.id == meta.displayId == 10068`，
  判据 367 无陷阱；也**不在** `已完成题号-API-1206.txt` 的 664 条里）
- 统计：**AC 1228 / sub 3874 = 31.70%**（2026-12-06 12:0x live `queryProblemset`）
- 限制：**1000 ms / 512 MiB**；checker = `lines`（caseSensitive）；
  `submittable=true`；`judgeInfo.subtasks = null`（单组，无子任务）；
  `judgeInfo` **无 `fileIo` 字段** ⇒ 标准 IO，不写 freopen（判据 385/393 不触发）
- tags：最小生成树
- type：Traditional；判据 349：全站 4442 道题里 title 含「牛奶」的**只有 10068**，
  无同名年份/版本变体
- 判据 398（并行代理选题）：本稿主选 **10068 sub=3874**；备选（均为 live 数）
  **#10086**「一本通 3.3 练习 3」Easy SSSP sub=2757 / acc=674、
  **#10208**「一本通 6.3 练习 3」SuperGCD sub=1566 / acc=538、
  **#10192**「一本通 5.6 练习 5」锯木厂选址 sub=1102 / acc=310。
  注意 SuperGCD 有同名不同版本 **#3747「SDOI2009」SuperGCD**（sub=344）——
  判据 349 的活例，选 10208 时不要拿 3747 的题面/数据（本稿未选，仅备注）
- 判据 399（历史提交）：`querySubmission(problemId=10068)` 最近 10 条公开提交
  **全部 Accepted 100**；讨论区两条「这数据太水了」+ 一条求数据加强，给出了本题
  唯一的真实坑：**「第二小」是严格大于 MST 的最小权重**（见下节）

## 三查（判据 381/384/387/404）

```text
① grep -qx "10068" 已完成题号-API-1206.txt ; echo rc=$?
   -> rc=1（未做）
② test -f work/easy/loj-10068.cpp ; echo rc=$?
   -> 本轮开工前 rc=1（无旧稿）；现在这个文件是本轮交付物
③ curl -sS --noproxy '*' -X POST https://api.loj.ac/api/submission/querySubmission \
     -H 'Content-Type: application/json' \
     -d '{"problemId":10068,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":5}'
   -> {"submissions":[],"progressSubscriptionKey":null,"hasSmallerId":false,"hasLargerId":false}
   对照 problemId=2143 同接口 -> 3 条 Accepted 100（接口可用，空数组不是故障）
④ getProblem 查 submittable（判据 404：queryProblemset 索引里没有这个字段）
   2026-12-06 现行写法（带 locale 会被 400 "property locale should not exist"）：
   curl -sS --noproxy '*' -X POST https://api.loj.ac/api/problem/getProblem \
     -H 'Content-Type: application/json' \
     -d '{"id":10068,"localizedContentsOfLocale":"zh_CN","samples":true,"judgeInfo":true}'
   -> meta.id = meta.displayId = 10068
      submissionCount=3874, acceptedSubmissionCount=1228
      submittable=true
      judgeInfo: timeLimit=1000, memoryLimit=512,
                 checker={type:"lines",caseSensitive:true},
                 subtasks=null, 无 fileIo
      samples: 4 4 / 1 2 100 / 2 4 200 / 2 3 250 / 3 4 100 -> 450
⑤ CLAIMS-1206-* 全表 grep 10068 -> 只有别的代理把它列为「备选/口径未明」，
   没有人写稿、没有 loj-10068.cpp，本稿不与任何在写稿冲突
```

## 题面（LOJ 原文，`getProblem` 落盘）

**题目描述**

Farmer John 要把他的牛奶运输到各个销售点。运输过程中，可以先把牛奶运输到一些销售点，
再由这些销售点分别运输到其他销售点。运输的总距离越小，运输的成本也就越低。Farmer John
期望低成本的运输，但他并不想让他的竞争对手知道他具体的运输方案，所以他希望采用费用
**第二小**的运输方案而不是最小的。现在请你帮忙找到该运输方案。

**输入格式**

第一行是两个整数 $N,M$，表示顶点数和边数；
接下来 $M$ 行每行 $3$ 个整数，$x,y,z$，表示一条路的两端 $x,y$ 和距离 $z$。

**输出格式**

仅一行，输出第二小方案。

**样例**

```text
输入
4 4
1 2 100
2 4 200
2 3 250
3 4 100
输出
450
```

**数据范围**：$1\le N\le 500$，$1\le M\le 10^4$，$1\le z\le 10^9$，**可能有重边**。

## 「第二小」的口径判定（这是本题唯一的真坑）

「第二小方案」= **严格大于 MST 权重的最小生成树权重**，不是「第二棵不同的生成树、
即使权重相同」。证据三条：

1. 讨论区 3256（chenshouao，2021）给出反例
   `4 4 / 1 2 3 / 1 4 4 / 2 3 4 / 3 4 4`：三棵最小树权重都是 11，
   楼主明确写 **答案 12**（若按非严格口径会答 11）。
2. 讨论区 1880：「非严格次小生成树加一句**最大边是否与所加边相等**判断就能 AC」
   ——这正是严格口径的修法（路径最大边等于新边时要退到严格次大）。
3. 2026-08-23 的公开 AC 代码 2618136 用的就是**维护路径最大 + 严格次大**的严格做法；
   另一批 AC 代码（2616842 / 2616524）是弱化版，只在弱数据下碰巧过。

对本数据，严格实现两边都安全：数据若含上述反例，严格实现输出 12；
若数据不含反例，严格实现同样能过（2618136 已真实 AC 证明）。

## 算法（严格次小生成树）

设 $T_0$ 为一棵 MST，权重 $W_0$。答案 = $\min\{W(T): T$ 生成树 $, W(T)>W_0\}$。

**引理（一次交换）**：取到严格次小的 $T$ 总可以由 $T_0$ 换一条边得到：
对任意 $f\in T\setminus T_0$，把 $f$ 加入 $T_0$ 得唯一环 $C$；MST 的环性质给出
$\max(C)\le w(f)$（否则用 $f$ 换掉环上更重的边会得到比 MST 更轻的树）。
若 $\max(C)<w(f)$，则 $T_0+f-\max(C)$ 是一棵权重 $>W_0$ 的生成树，由 $T$ 的最小性
其权重 $\ge W(T)$；若 $\max(C)=w(f)$，取环上不在 $T$ 的边（存在，因为 $T$ 无环）
换掉，同样得到不超过 $W(T)$ 的一次交换树。因此
$$\text{ans}=\min_{f=(u,v,w)\notin T_0}\big(W_0-d(u,v)+w\big),$$
其中 $d(u,v)$ 是 $T_0$ 上 $u..v$ 路径上**权重 $<w$ 的最大边**。

实现：先 Kruskal 求 $T_0$。因 $N\le 500$，从每个点做一次 MST 上的 DFS，递推维护
该点到其余点的**最大边 $mx1$ 与严格次大边 $mx2$**，得到 $N^2$ 的表。再扫描所有非树边：

- $mx1<w$：换掉 $mx1$；
- $mx1=w$：换掉严格次大的 $mx2$（存在才算候选）；
- $mx1>w$：MST 上不会发生（环性质），忽略。

**复杂度**：$O(M\log M+N^2)$ 时间，$O(M+N^2)$ 空间（两张表各约 2 MiB）。
无取模、无逆元、无浮点、无移位、无 clamp。

**边界**：重边会被 Kruskal 正常处理（非树的那条 $mx1$ 等于自身权重，自动被拒或落到
$mx2$）；自环不进生成树，直接跳过；不连通或无严格更大生成树时题面无定义，
本实现输出 `-1`（官方数据不会出现，所有公开 AC 代码也都默认连通）。

## 子任务覆盖表（judgeInfo.subtasks = null，单组）

| 组 | 限制 | 覆盖方式 | 状态 |
|---|---|---|---|
| 全部测试点（单组，无 subtask） | $N\le500$，$M\le10^4$，$z\le10^9$，重边 | `big1`：n=500、m=10000、连通、权 1..1e9、含重边；`big2`：n=500 链 + 9950 条等权平行边；`eq4` 等权完全图；`n=1`；`n=2` 平行边 | ✅ 全过 |

## 样例 + 自造反例（oracle = 独立暴力枚举所有生成树）

| # | 输入 | 期望 | 覆盖点 |
|---|---|---|---|
| S | 4 4 / 1 2 100 / 2 4 200 / 2 3 250 / 3 4 100 | 450 | 官方样例 |
| C1 | 4 4 / 1 2 3 / 1 4 4 / 2 3 4 / 3 4 4 | 12 | **严格口径反例**（三棵 MST 同权 11） |
| C2 | 3 3 / 1 2 5 / 2 3 3 / 1 3 5 | 10 | 必须用严格次大 $mx2$（$w=mx1$） |
| C3 | 4 4 / 1 2 5 / 2 3 5 / 3 4 3 / 1 4 5 | 15 | 路径最大重复时用 $mx2=3$ |
| C4 | 2 2 / 1 2 5 / 1 2 5 | -1 | 无严格更大生成树 |
| C5 | 2 2 / 1 2 5 / 1 2 7 | 7 | 重边 + 唯一交换 |
| C6 | 3 1 / 1 2 5 | -1 | 不连通（题面无定义） |
| C7 | 1 1 / 1 1 5 | -1 | n=1 退化 |
| C8 | 4 6 / 每条 7 | -1 | 等权完全图，无严格更大树 |
| C9 | 2 2 / 1 2 1000000000 / 1 2 999999999 | 1000000000 | 1e9 边界，long long |
| C10 | 5 6 / 1 2 1 / 2 3 2 / 3 4 3 / 4 5 4 / 1 3 2 / 1 5 9 | 11 | 多非树边竞争 |

C1–C10 全部与暴力 oracle 逐字节一致（见下）。

## 验证记录（2026-12-06 本轮实测）

- **对拍**：`/tmp/w10068/brute.cpp` 是独立暴力（`__builtin_popcount` 枚举 $n-1$ 条边
  的所有子集 + 并查集判树，与解法不共享任何结构）。7 组随机共 **3500 组**
  （G1 小带权 1..4 重平局 / G2 n≤6 / G3 全 1 权 → 大量 -1 / G4 平行边 / G5 不连通 /
  G6 n=6..8 / G7 小权）**0 失配**；负对照（同一支最终二进制）**0 失配**。
- **变异**（`/tmp/w10068/mutate.py`，每组 150 例）：10 个非等价变异 **10/10 被杀**
  （丢次大更新 / 只用 mx1 / `w>=b1` / Kruskal 降序 / 无条件用 mx2 / `top1<=w` /
  删不连通守卫 / DFS 传旧最大值 / mx2 重复 mx1 / 答案差 1）。
  等价变异 2 个（原理：① `cand>=mst` 与 `cand>mst` 等价，因为两支都保证
  `removed<w` ⇒ `cand>mst`；② 删 `u==v` 跳过等价，因为 `mx1[u][u]=NEG` 被下一行
  `top1==NEG` 拦住），实测均 0 失配。另一个「初值 0 代替 NEG」的假设被证伪
  （G3 杀 105 例），说明该守卫不是装饰。
- **ASan + UBSan**：`-fsanitize=address,undefined -fno-sanitize-recover=undefined`，
  `big1`/`big2`/`eq4` 全部 rc=0、0 行 sanitizer 报告，输出与 `-O2` 版一致。
- **大图独立复核**：`pycheck.py`（Python，另写一遍 Kruskal + BFS 路径 top2）
  在 `big1` 上给出 **14866647332**，与 C++ 逐字节一致；n=50/m=300 的 5 组随机也全一致。
- **编译/风格**：`-std=c++14 -O2 -Wall -Wextra -Werror` **0 警告**；源码
  **纯 ASCII（0 个非 ASCII 字节）**；无 freopen / 浮点 / 移位 / clamp / 模逆。
- **性能**：`big1`（n=500,m=10000）10 次中位 **8.2 ms**（min 7.5 / max 11.4），
  峰值 RSS **5.7 MiB**（限制 1000 ms / 512 MiB）。

## 19 条硬规矩自检

1. ✅ 题面已落盘（本文件按 `getProblem` 原文抄录，样例逐字节核对）；2. ✅ 查旧稿（无）；
3. ✅ 子任务覆盖表；4. ✅ 一次交换引理 + 证明进 `loj-10068.cpp` 注释；
5. 构造题不适用（非构造）；6. 闭合公式不适用；7. ✅ 无静默 clamp（不可达/无解显式 -1）；
8. ✅ 对拍 3500 组 + 变异按组报 + 负对照 0；9. ✅ 等价变异写出原理；
10. ✅ 无 `int>>b`；11. ✅ 自造反例 C1–C10（C1 就是讨论区反例）；
12. ✅ ASan+UBSan 在 max n 跑；13. ✅ 口径疑点已用证据纠正（严格口径，非「未明」）；
14. ✅ 变异 run < 2 min；15. ✅ 全程没用 sed BRE `\+`；16. ✅ 对拍差异先怀疑/核对 oracle；
17. ✅ 纯 ASCII + 无浮点；18. 浮点多打印不适用；19. 模逆不适用。

## 交付物

- `work/easy/loj-10068.cpp`：8766 B / 248 行 / 纯 ASCII / 无 TAB，
  sha256 `829774804509c9ac943901fe9eaf1f01c8869da94bbbb0bf7df77e2e0ace2015`
- `work/easy/loj10068_statement.md`：本文件
- 辅助（不入库）：`/tmp/w10068/`（brute.cpp、harness.py、mutate.py、pycheck.py、大测试）
